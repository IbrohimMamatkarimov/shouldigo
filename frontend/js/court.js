// Present the arguments returned by the shared C++ rules.
window.App = window.App || {};

App.court = (function () {
  const byId = (id) => document.getElementById(id);
  const wardrobeKey = "class-act.wardrobe.v1";
  const outfits = {
    judge: ["Court robes", "Objection. The snooze button is leading the witness.", "Open any ordinary case."],
    poncho: ["Rain poncho", "The court accepts wet socks as evidence.", "Choose Rainy or Storm."],
    pillow: ["Travel pillow", "Counsel for the commute requests a neck break.", "Try a commute over 15 km without rain or a storm."],
    cap: ["Graduation cap", "The lecture material has entered Exhibit A.", "Rate the class at least 8/10 with a short commute and no rain or storm."]
  };
  const weatherNames = ["", "Sunny", "Cloudy", "Rainy", "Snowy", "Storm"];
  let unlocked = new Set();

  function chooseOutfit(situation) {
    const weather = Number(situation.weather);
    if (weather === 3 || weather === 5) return "poncho";
    if (Number(situation.distanceKm) > 15) return "pillow";
    if (Number(situation.importance) >= 8) return "cap";
    return "judge";
  }

  function wearOutfit(outfit) {
    const [name, quip] = outfits[outfit];
    byId("result").dataset.outfit = outfit;
    byId("outfit-name").textContent = "Judge Pigeon · " + name;
    byId("outfit-quip").textContent = quip;
    for (const button of byId("wardrobe-list").querySelectorAll("button")) {
      button.setAttribute("aria-pressed", String(button.dataset.costume === outfit));
    }
  }

  function discoverOutfit(outfit) {
    try {
      const saved = JSON.parse(localStorage.getItem(wardrobeKey) || "[]");
      if (Array.isArray(saved)) {
        for (const item of saved) {
          if (Object.hasOwn(outfits, item)) unlocked.add(item);
        }
      }
    } catch {
      // Outfit discovery still works for the current page.
    }
    unlocked.add(outfit);
    try {
      localStorage.setItem(wardrobeKey, JSON.stringify([...unlocked]));
    } catch {
      // Some browsers block storage for the current page.
    }
    byId("wardrobe-summary").textContent = `Wardrobe · ${unlocked.size}/4 found`;
    const items = Object.entries(outfits).map(([id, [label, , hint]]) => {
      const item = document.createElement("li");
      if (unlocked.has(id)) {
        const button = document.createElement("button");
        button.type = "button";
        button.dataset.costume = id;
        button.textContent = "Wear " + label.toLowerCase();
        button.addEventListener("click", () => wearOutfit(id));
        item.append(button);
      } else {
        item.textContent = `${label} · ${hint}`;
      }
      return item;
    });
    byId("wardrobe-list").replaceChildren(...items);
    wearOutfit(outfit);
  }

  function showArguments(id, factors, side) {
    const matches = factors.filter(({ value }) => side * value > 0);
    matches.sort((a, b) => side * (b.value - a.value));
    const items = matches.slice(0, 2).map(({ label, input }) => {
      const item = document.createElement("li");
      const description = document.createElement("span");
      description.textContent = label + " ";
      const answer = document.createElement("small");
      answer.textContent = input;
      description.append(answer);
      item.className = "argument-evidence";
      item.append(description);
      return item;
    });
    if (!items.length) {
      const item = document.createElement("li");
      item.textContent = side < 0 ? "No arguments for staying back." : "No arguments for going.";
      items.push(item);
    }
    byId(id).replaceChildren(...items);
  }

  function showEvidence(situation, score) {
    const factors = [
      { label: "Attendance", input: situation.attendance + "%", value: score.attendance },
      { label: "Class importance", input: situation.importance + "/10", value: score.importance },
      { label: "Teacher strictness", input: situation.strictness + "/10", value: score.strictness },
      { label: "Sleep", input: situation.sleepHours + " h", value: score.sleep },
      { label: "Commute", input: situation.distanceKm + " km", value: score.distance },
      { label: "Weather", input: weatherNames[Number(situation.weather)], value: score.weather }
    ];
    showArguments("case-for", factors, 1);
    showArguments("case-against", factors, -1);
    const rows = factors.flatMap(({ label, input, value }) => {
      const name = document.createElement("dt");
      name.textContent = `${label} · ${input}`;
      const amount = document.createElement("dd");
      amount.textContent = value === 0 ? "Neutral" : value > 0 ? "Favors class" : "Favors staying";
      return [name, amount];
    });
    byId("evidence-list").replaceChildren(...rows);
  }

  function explainRuling(situation, evidence) {
    if (evidence.override) {
      return `${situation.attendance}% attendance is below 75%, so the attendance rule calls for GO.`;
    }
    return `At ${situation.attendance}% attendance, the court weighs both sides of the case.`;
  }

  function showRuling(reveal) {
    byId("case-panel").hidden = reveal;
    byId("ruling-panel").hidden = !reveal;
    if (reveal) byId("verdict").focus();
  }

  byId("hear-ruling").addEventListener("click", () => showRuling(true));
  byId("review-case").addEventListener("click", () => {
    showRuling(false);
    byId("hear-ruling").focus();
  });

  function present(situation, evidence, record) {
    discoverOutfit(chooseOutfit(situation));
    byId("wardrobe-summary").parentElement.open = false;
    byId("result").dataset.reaction = evidence.override ? "attendance" : record.type;
    showEvidence(situation, evidence);
    byId("court-reason").textContent = explainRuling(situation, evidence);
    byId("case-evidence").open = false;
    showRuling(false);
  }

  return { present };
})();
