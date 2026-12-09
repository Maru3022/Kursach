let game = null;
function showState(state) {
  document.querySelectorAll(".cell").forEach((button, index) => {
    const value = state.cells[index] || "";
    button.textContent = value === "X" ? "✕" : value === "O" ? "○" : "";
    button.classList.toggle("o", value === "O");
    button.disabled = Boolean(value) || state.finished;
  });
  document.getElementById("message").textContent = state.message;
  document.getElementById("games").textContent = state.games;
  document.getElementById("wins").textContent = state.wins;
  document.getElementById("draws").textContent = state.draws;
  document.getElementById("losses").textContent = state.losses;
  document.getElementById("mode").value = state.mode;
  document.getElementById("difficulty").value = state.difficulty;
  document.getElementById("difficulty-wrap").style.display = state.mode === "computer" ? "flex" : "none";
}
function connect() {
  if (typeof QWebChannel === "undefined" || !window.qt) {
    document.getElementById("message").textContent = "Не удалось подключиться к игровому модулю";
    return;
  }
  new QWebChannel(qt.webChannelTransport, channel => {
    game = channel.objects.game;
    game.stateChanged.connect(showState);
    game.newGame();
  });
}
document.addEventListener("DOMContentLoaded", () => {
  document.querySelectorAll(".cell").forEach(button => button.addEventListener("click", () => {
    if (game) game.playCell(Number(button.dataset.cell));
  }));
  document.getElementById("new-game").addEventListener("click", () => game && game.newGame());
  document.getElementById("mode").addEventListener("change", event => game && game.setMode(event.target.value));
  document.getElementById("difficulty").addEventListener("change", event => game && game.setDifficulty(Number(event.target.value)));
  connect();
});
