// ui.js — everything that reads from or draws on the page.
window.App = window.App || {};

App.ui = (function () {
  const $ = (id) => document.getElementById(id);
  const COLORS = { go: "var(--go)", maybe: "var(--maybe)", skip: "var(--skip)" };

  const MEMES = {
    attendance: "When your attendance enters the chat.",
    go: "Backpack equipped. Main quest accepted.",
    maybe: "The vibes are still in committee.",
    skip: "My pillow made a strong case."
  };

  // Read the form into a plain "situation" object
  function readSituation(form) {
    return Object.fromEntries(new FormData(form));
  }

  // Keep the number next to each slider in sync
  function bindSliderLabels(form) {
    form.querySelectorAll('input[type="range"]').forEach((input) => {
      const label = form.querySelector(`[data-show="${input.name}"]`);
      input.addEventListener("input", () => (label.textContent = input.value));
    });
  }

  function showResult(r, attendance) {
    const reaction = attendance < 75 ? "attendance" : r.type;
    $("result").dataset.reaction = reaction;
    $("meme-caption").textContent = MEMES[reaction];
    $("score").textContent = r.score;
    $("meter-fill").style.width = r.score + "%";
    $("meter-fill").style.background = COLORS[r.type];
    $("verdict").textContent = r.verdict;
    $("go-meter").setAttribute("aria-valuenow", r.score);
    $("verdict").className = r.type;
    $("reason").textContent = r.reason;
  }

  function renderHistory(list) {
    const ol = $("history-list");
    ol.innerHTML = "";
    $("history-empty").classList.toggle("hidden", list.length > 0);

    // Newest first
    list.slice().reverse().forEach((r) => {
      const li = document.createElement("li");
      const verdict = document.createElement("strong");
      verdict.className = r.type;
      verdict.textContent = `[${r.score}] ${r.verdict}`;
      const reason = document.createElement("small");
      reason.textContent = " " + r.reason;
      li.append(verdict, reason);
      ol.appendChild(li);
    });
  }

  return { readSituation, bindSliderLabels, showResult, renderHistory };
})();
