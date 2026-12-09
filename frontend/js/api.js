// api.js — the only file that talks to the C++ server.
window.App = window.App || {};

App.api = (function () {
  async function request(method, url, body) {
    const res = await fetch(url, { method, body });
    const data = await res.json();
    if (!res.ok) throw new Error(data.error || "Something went wrong.");
    return data;
  }

  return {
    // situation → { score, type, verdict, reason }  (C++ also saves it to history)
    decide: (situation) => request("POST", "/api/decide", new URLSearchParams(situation)),
    getHistory: () => request("GET", "/api/history"),
    clearHistory: () => request("DELETE", "/api/history")
  };
})();
