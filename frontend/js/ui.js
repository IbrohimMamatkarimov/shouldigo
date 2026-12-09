// ui.js — everything that reads from or draws on the page.
window.App = window.App || {};

App.ui = (function () {
  const $ = (id) => document.getElementById(id);
  const COLORS = { go: "var(--go)", maybe: "var(--maybe)", skip: "var(--skip)" };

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

  function showResult(r) {
    $("result").classList.remove("hidden");
    $("score").textContent = r.score;
    $("meter-fill").style.width = r.score + "%";
    $("meter-fill").style.background = COLORS[r.type];
    $("verdict").textContent = "VERDICT: " + r.verdict;
    $("verdict").className = r.type;
    $("reason").textContent = r.reason;
  }

  function showError(message) {
    $("result").classList.remove("hidden");
    $("score").textContent = "?";
    $("meter-fill").style.width = "0";
    $("verdict").textContent = "Oops";
    $("verdict").className = "skip";
    $("reason").textContent = message;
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

  return { readSituation, bindSliderLabels, showResult, showError, renderHistory };
})();
