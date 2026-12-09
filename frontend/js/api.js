window.App = window.App || {};

App.api = (function () {
  const fields = [
    ["attendance", "attendance", 0, 100],
    ["importance", "class importance", 1, 10, true],
    ["distanceKm", "distance", 0, 200],
    ["sleepHours", "sleep", 0, 24],
    ["strictness", "instructor strictness", 1, 10, true],
    ["weather", "weather", 1, 5, true]
  ];
  const outcomes = [
    ["go", "Go to class."],
    ["maybe", "Maybe."],
    ["skip", "Consider skipping."],
    ["go", "Go to class."]
  ];
  const storageKey = "class-act.history.v1";
  const historyLimit = 100;
  let sessionHistory = [];
  let storageAvailable = true;
  let modulePromise;
  const lastReasonByVerdict = new Map();

  async function request(method, url, body) {
    const response = await fetch(url, { method, body });
    const data = await response.json();
    if (!response.ok) throw new Error(data.error || "Couldn’t reach the class checker.");
    return data;
  }

  function readHistory() {
    if (!storageAvailable) return sessionHistory;
    let raw;
    try {
      raw = localStorage.getItem(storageKey);
    } catch {
      storageAvailable = false;
      return sessionHistory;
    }
    if (!raw) return [];
    try {
      const entries = JSON.parse(raw);
      if (Array.isArray(entries)) {
        return entries.filter((entry) =>
          entry && Number.isInteger(entry.score) && entry.score >= 0 && entry.score <= 100 &&
          ["go", "maybe", "skip"].includes(entry.type) &&
          typeof entry.verdict === "string" && typeof entry.reason === "string"
        ).slice(-historyLimit);
      }
    } catch {
      // Recover from a malformed local history value.
    }
    return [];
  }

  function writeHistory(entries) {
    sessionHistory = entries;
    if (!storageAvailable) return;
    try {
      localStorage.setItem(storageKey, JSON.stringify(entries));
    } catch {
      storageAvailable = false;
    }
  }

  async function loadScoringModule() {
    const response = await fetch("assets/decision.wasm?v=4");
    if (!response.ok) throw new Error("Couldn’t load the score calculator. Try refreshing the page.");
    const { instance } = await WebAssembly.instantiate(await response.arrayBuffer());
    return instance.exports;
  }

  function readValues(situation) {
    return fields.map(([key, label, min, max, integer]) => {
      const raw = situation[key];
      const value = Number(raw);
      if (!raw?.trim() || !Number.isFinite(value) || value < min || value > max ||
          (integer && !Number.isInteger(value))) {
        throw new Error("Check the value for " + label + ".");
      }
      return value;
    });
  }

  function getScoring() {
    modulePromise ??= loadScoringModule().catch((error) => {
      modulePromise = undefined;
      throw error;
    });
    return modulePromise;
  }

  async function evidence(situation) {
    const values = readValues(situation);
    const scoring = await getScoring();
    const pointer = scoring.case_for_browser(...values);
    // Copy the values before the next call can reuse the WebAssembly buffer.
    const [attendance, importance, strictness, sleep, distance, weather, total, base, override] =
      new Float64Array(scoring.memory.buffer, pointer, 9);
    return { attendance, importance, strictness, sleep, distance, weather, total, base, override };
  }

  async function decideInBrowser(situation) {
    const values = readValues(situation);
    const scoring = await getScoring();
    const packed = scoring.decide_for_browser(...values);
    const verdictCode = Math.floor(packed / 101);
    const [type, verdict] = outcomes[verdictCode];
    const decoder = new TextDecoder();
    const memory = new Uint8Array(scoring.memory.buffer);
    const messages = Array.from({ length: scoring.message_count_for_browser(verdictCode) }, (_, index) => {
      const pointer = scoring.message_for_browser(verdictCode, index);
      return decoder.decode(memory.subarray(pointer, memory.indexOf(0, pointer)));
    });
    const history = readHistory();
    const previous = lastReasonByVerdict.get(verdictCode) ?? history.at(-1)?.reason;
    const choices = messages.length > 1 ? messages.filter((message) => message !== previous) : messages;
    const reason = choices[Math.floor(Math.random() * choices.length)];
    lastReasonByVerdict.set(verdictCode, reason);
    const record = { score: packed % 101, type, verdict, reason };
    writeHistory([...history, record].slice(-historyLimit));
    return record;
  }

  if (window.ClassActNative) {
    return {
      evidence,
      decide: (situation) => request("POST", "/api/decide", new URLSearchParams(situation)),
      getHistory: () => request("GET", "/api/history"),
      clearHistory: () => request("DELETE", "/api/history")
    };
  }
  return {
    evidence,
    decide: decideInBrowser,
    getHistory: async () => readHistory(),
    clearHistory: async () => writeHistory([])
  };
})();
