document.addEventListener("DOMContentLoaded", () => {
  const form = document.getElementById("class-form");
  const submit = form.querySelector('button[type="submit"]');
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

  form.addEventListener("submit", async (event) => {
    event.preventDefault();
    if (submit.disabled) return;
    submit.disabled = true;
    errorMessage.hidden = true;
    try {
      const record = await App.api.decide(App.ui.readSituation(form));
      App.ui.showResult(record);
      await refreshHistory();
      document.getElementById("result").scrollIntoView({ block: "nearest" });
    } catch (error) {
      showError(error);
    } finally {
      submit.disabled = false;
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
