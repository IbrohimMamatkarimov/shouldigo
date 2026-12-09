document.addEventListener("DOMContentLoaded", () => {
  const form = document.getElementById("class-form");
  const submit = form.querySelector('button[type="submit"]');
  const demo = document.getElementById("rain-demo");
  const resultPanel = document.getElementById("result");
  const reroll = document.getElementById("reroll");
  const close = resultPanel.querySelector(".close-verdict");
  const dialogError = document.getElementById("dialog-error");
  let returnFocus = submit;
  const clear = document.getElementById("clear-history");
  const errorMessage = document.getElementById("app-error");

  async function refreshHistory() {
    const history = await App.api.getHistory();
    App.ui.renderHistory(history);
    clear.disabled = history.length === 0;
  }

  function showError(error) {
    errorMessage.textContent = error.message;
    errorMessage.hidden = false;
  }

  App.ui.bindSliderLabels(form);
  refreshHistory().catch(showError);

  close.addEventListener("click", () => resultPanel.close());
  resultPanel.addEventListener("close", () => returnFocus.focus());
  reroll.addEventListener("click", () => form.requestSubmit());

  demo.addEventListener("click", () => {
    const rainyDay = { attendance: 40, importance: 9, strictness: 8, sleepHours: 3, distanceKm: 28 };
    for (const [name, value] of Object.entries(rainyDay)) {
      const input = form.elements.namedItem(name);
      input.value = value;
      input.dispatchEvent(new Event("input"));
    }
    form.elements.namedItem("weather").value = "3";
    form.requestSubmit(submit);
  });

  form.addEventListener("submit", async (event) => {
    event.preventDefault();
    if (submit.disabled) return;
    const rerolling = resultPanel.open;
    if (!rerolling) returnFocus = document.activeElement === demo ? demo : submit;
    submit.disabled = true;
    demo.disabled = true;
    reroll.setAttribute("aria-disabled", "true");
    errorMessage.hidden = true;
    dialogError.hidden = true;
    try {
      const situation = App.ui.readSituation(form);
      const evidence = rerolling ? null : await App.api.evidence(situation);
      const record = await App.api.decide(situation);
      App.ui.showResult(record);
      if (evidence) App.court.present(situation, evidence, record);
      if (!rerolling) resultPanel.showModal();
      await refreshHistory();
    } catch (error) {
      if (resultPanel.open) {
        dialogError.textContent = error.message;
        dialogError.hidden = false;
      } else {
        showError(error);
      }
    } finally {
      submit.disabled = false;
      demo.disabled = false;
      reroll.removeAttribute("aria-disabled");
      if (!resultPanel.open) returnFocus.focus();
    }
  });

  clear.addEventListener("click", async () => {
    if (!confirm("Clear your saved verdicts?")) return;
    clear.disabled = true;
    errorMessage.hidden = true;
    try {
      await App.api.clearHistory();
      await refreshHistory();
    } catch (error) {
      clear.disabled = false;
      showError(error);
    }
  });

  if (!window.ClassActNative) {
    window.addEventListener("storage", refreshHistory);
  }
});
