// app.js — connects the pieces: form → C++ server → page.
document.addEventListener("DOMContentLoaded", () => {
  const form = document.getElementById("class-form");

  async function refreshHistory() {
    App.ui.renderHistory(await App.api.getHistory());
  }

  App.ui.bindSliderLabels(form);
  refreshHistory().catch(() =>
    App.ui.showError("Can't reach the C++ server. Is it running? (make run)")
  );

  form.addEventListener("submit", async (event) => {
    event.preventDefault();
    try {
      const record = await App.api.decide(App.ui.readSituation(form));
      App.ui.showResult(record);
      await refreshHistory();
    } catch (err) {
      App.ui.showError(err.message);
    }
  });

  document.getElementById("clear-history").addEventListener("click", async () => {
    if (!confirm("Wipe all past verdicts?")) return;
    await App.api.clearHistory();
    await refreshHistory();
  });
});
