document.addEventListener("DOMContentLoaded", () => {
  const form = document.getElementById("class-form");
  const submit = form.querySelector('button[type="submit"]');
  const demo = document.getElementById("rain-demo");
  const resultPanel = document.getElementById("result");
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

  demo.addEventListener("click", () => {
    const rainyDay = { attendance: 40, importance: 9, strictness: 8, sleepHours: 3, distanceKm: 28 };
    for (const [name, value] of Object.entries(rainyDay)) {
      const input = form.elements.namedItem(name);
      input.value = value;
      input.dispatchEvent(new Event("input"));
    }
    form.elements.namedItem("weather").value = "3";
    form.requestSubmit();
  });

  form.addEventListener("submit", async (event) => {
    event.preventDefault();
    if (submit.disabled) return;
    submit.disabled = true;
    demo.disabled = true;
    errorMessage.hidden = true;
    try {
      const record = await App.api.decide(App.ui.readSituation(form));
      App.ui.showResult(record);
      await refreshHistory();
      resultPanel.scrollIntoView({ block: "nearest" });
      if (!matchMedia("(prefers-reduced-motion: reduce)").matches) {
        resultPanel.animate(
          [{ transform: "translateY(8px)", opacity: 0.65 }, { transform: "translateY(0)", opacity: 1 }],
          { duration: 220, easing: "ease-out" }
        );
      }
    } catch (error) {
      showError(error);
    } finally {
      submit.disabled = false;
      demo.disabled = false;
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
