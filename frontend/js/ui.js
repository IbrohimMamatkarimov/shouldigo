// ui.js — everything that reads from or draws on the page.
window.App = window.App || {};

App.ui = (function () {
  const $ = (id) => document.getElementById(id);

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
    $("verdict").textContent = r.verdict;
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
      verdict.textContent = r.verdict;
      const reason = document.createElement("small");
      reason.textContent = " " + r.reason;
      li.append(verdict, reason);
      ol.appendChild(li);
    });
  }

  return { readSituation, bindSliderLabels, showResult, renderHistory };
})();
