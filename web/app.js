let game = null;

class Signal {
  constructor() { this.listeners = []; }
  connect(listener) { this.listeners.push(listener); }
  emit(value) { this.listeners.forEach(listener => listener(value)); }
}

function otherMark(mark) { return mark === "X" ? "O" : "X"; }

function evaluateBoard(cells) {
  const lines = [[0,1,2],[3,4,5],[6,7,8],[0,3,6],[1,4,7],[2,5,8],[0,4,8],[2,4,6]];
  for (const line of lines) {
    const [a,b,c] = line;
    if (cells[a] && cells[a] === cells[b] && cells[a] === cells[c]) return cells[a];
  }
  return cells.every(Boolean) ? "D" : "";
}

function chooseMove(board, difficulty, mark) {
  const free = board.map((value, index) => value ? -1 : index).filter(index => index >= 0);
  if (!free.length) return -1;
  if (difficulty <= 0) return free[Math.floor(Math.random() * free.length)];

  const opponent = otherMark(mark);
  const immediateWin = (cells, symbol) => {
    for (const index of free) {
      const next = cells.slice();
      next[index] = symbol;
      if (evaluateBoard(next) === symbol) return index;
    }
    return -1;
  };

  const winning = immediateWin(board, mark);
  if (winning >= 0) return winning;
  const blocking = immediateWin(board, opponent);
  if (blocking >= 0) return blocking;

  if (difficulty === 1) {
    if (board[4] === "") return 4;
    const corners = [0, 2, 6, 8].filter(index => board[index] === "");
    if (corners.length) return corners[Math.floor(Math.random() * corners.length)];
    return free[Math.floor(Math.random() * free.length)];
  }

  function minimax(cells, current, depth) {
    const result = evaluateBoard(cells);
    if (result === mark) return 10 - depth;
    if (result === opponent) return depth - 10;
    if (result === "D") return 0;

    const choices = cells.map((value, index) => value ? -1 : index).filter(index => index >= 0);
    let best = current === mark ? -Infinity : Infinity;
    for (const index of choices) {
      const next = cells.slice();
      next[index] = current;
      const score = minimax(next, otherMark(current), depth + 1);
      best = current === mark ? Math.max(best, score) : Math.min(best, score);
    }
    return best;
  }

  let bestIndex = free[0];
  let bestScore = -Infinity;
  for (const index of free) {
    const next = board.slice();
    next[index] = mark;
    const score = minimax(next, opponent, 1);
    if (score > bestScore) {
      bestScore = score;
      bestIndex = index;
    }
  }
  return bestIndex;
}

class BrowserGameController {
  constructor() {
    this.stateChanged = new Signal();
    this.tournamentChanged = new Signal();
    this.mode = "computer";
    this.difficulty = 1;
    this.stats = this.loadStats();
    this.newGame();
    this.tournament = null;
    this.tournamentGame = this.emptyGame();
    this.currentMatch = -1;
  }

  emptyGame() { return { cells: Array(9).fill(""), turn: "X", result: "" }; }

  loadStats() {
    try {
      const saved = JSON.parse(localStorage.getItem("ttt.preview.stats") || "{}");
      return { games: Number(saved.games || 0), wins: Number(saved.wins || 0),
        draws: Number(saved.draws || 0), losses: Number(saved.losses || 0) };
    } catch { return { games: 0, wins: 0, draws: 0, losses: 0 }; }
  }

  saveStats() {
    localStorage.setItem("ttt.preview.stats", JSON.stringify(this.stats));
  }

  newGame() {
    this.normalGame = this.emptyGame();
    this.normalCounted = false;
    this.emitGame();
  }

  setMode(mode) {
    this.mode = mode === "human" ? "human" : "computer";
    this.newGame();
  }

  setDifficulty(value) {
    const parsed = Number(value);
    if (parsed >= 0 && parsed <= 2) this.difficulty = parsed;
    this.emitGame();
  }

  playCell(index) {
    if (index < 0 || index > 8 || this.normalGame.result || this.normalGame.cells[index]) return;
    if (this.mode === "computer" && this.normalGame.turn === "O") return;
    this.applyMove(this.normalGame, index);
    this.onNormalMove();
  }

  applyMove(target, index) {
    if (target.result || target.cells[index]) return false;
    target.cells[index] = target.turn;
    target.result = evaluateBoard(target.cells);
    if (!target.result) target.turn = otherMark(target.turn);
    return true;
  }

  onNormalMove() {
    if (this.normalGame.result) {
      if (!this.normalCounted) {
        this.normalCounted = true;
        this.stats.games++;
        if (this.normalGame.result === "X") this.stats.wins++;
        else if (this.normalGame.result === "O") this.stats.losses++;
        else this.stats.draws++;
        this.saveStats();
      }
      this.emitGame();
      return;
    }
    this.emitGame();
    if (this.mode === "computer" && this.normalGame.turn === "O") {
      window.setTimeout(() => {
        if (this.normalGame.result || this.mode !== "computer") return;
        const move = chooseMove(this.normalGame.cells, this.difficulty, "O");
        if (move >= 0) this.applyMove(this.normalGame, move);
        this.onNormalMove();
      }, 260);
    }
  }

  emitGame() {
    const result = this.normalGame?.result || "";
    const message = result === "D" ? "Ничья"
      : result ? "Победили " + result
      : this.mode === "computer" && this.normalGame.turn === "O" ? "Ход компьютера"
      : "Ход " + this.normalGame.turn;
    this.stateChanged.emit({
      cells: this.normalGame.cells.slice(), message, finished: Boolean(result),
      mode: this.mode, difficulty: this.difficulty, games: this.stats.games,
      wins: this.stats.wins, draws: this.stats.draws, losses: this.stats.losses
    });
  }

  createTournament(participants, target) {
    const valid = Array.isArray(participants) && participants.length === 8;
    if (!valid) return;
    this.tournament = {
      started: true, target: Number(target), players: participants.map((p, index) => ({
        name: String(p.name || ("Участник " + (index + 1))),
        type: ["human", "easy", "medium", "hard"].includes(p.type) ? p.type : "human"
      })),
      matches: Array.from({ length: 7 }, (_, index) => ({
        player: index < 4 ? [index * 2, index * 2 + 1] : [-1, -1],
        wins: [0, 0], draws: 0, games: 0, xPlayer: 0,
        available: index < 4, completed: false, winner: -1, roundRecorded: false
      })),
      champion: -1
    };
    this.currentMatch = -1;
    this.tournamentGame = this.emptyGame();
    this.emitTournament();
  }

  startTournamentMatch(matchIndex) {
    const match = this.tournament?.matches[matchIndex];
    if (!match || !match.available || match.completed ||
        (this.currentMatch !== -1 && this.currentMatch !== matchIndex)) return;
    this.currentMatch = matchIndex;
    this.tournamentGame = this.emptyGame();
    this.emitTournament();
    window.setTimeout(() => this.runTournamentComputerTurn(), 220);
  }

  currentTournamentParticipant() {
    if (!this.tournament || this.currentMatch < 0) return -1;
    const match = this.tournament.matches[this.currentMatch];
    const slot = this.tournamentGame.turn === "X" ? match.xPlayer : 1 - match.xPlayer;
    return match.player[slot];
  }

  playTournamentCell(index) {
    if (index < 0 || index > 8 || this.currentMatch < 0 || this.tournamentGame.result ||
        this.tournamentGame.cells[index]) return;
    const participant = this.currentTournamentParticipant();
    if (participant < 0 || this.tournament.players[participant].type !== "human") return;
    if (!this.applyMove(this.tournamentGame, index)) return;
    if (this.tournamentGame.result) this.finishTournamentGame();
    else {
      this.emitTournament();
      window.setTimeout(() => this.runTournamentComputerTurn(), 220);
    }
  }

  finishTournamentGame() {
    const match = this.tournament.matches[this.currentMatch];
    const result = this.tournamentGame.result;
    match.games++;
    match.roundRecorded = true;
    if (result === "D") match.draws++;
    else {
      const winnerSlot = result === "X" ? match.xPlayer : 1 - match.xPlayer;
      match.wins[winnerSlot]++;
      if (match.wins[winnerSlot] >= this.tournament.target) {
        match.completed = true;
        match.available = false;
        match.winner = match.player[winnerSlot];
        this.advanceWinner(this.currentMatch, match.winner);
        this.currentMatch = -1;
      }
    }
    this.emitTournament();
  }

  advanceWinner(matchIndex, winner) {
    if (matchIndex < 4) {
      const next = 4 + Math.floor(matchIndex / 2);
      const slot = matchIndex % 2;
      this.tournament.matches[next].player[slot] = winner;
      this.tournament.matches[next].available =
        this.tournament.matches[next].player[0] >= 0 &&
        this.tournament.matches[next].player[1] >= 0;
    } else if (matchIndex < 6) {
      const next = this.tournament.matches[6];
      next.player[matchIndex - 4] = winner;
      next.available = next.player[0] >= 0 && next.player[1] >= 0;
    } else {
      this.tournament.champion = winner;
    }
  }

  nextTournamentGame() {
    if (this.currentMatch < 0) return;
    const match = this.tournament.matches[this.currentMatch];
    if (!match.roundRecorded || match.completed) return;
    match.xPlayer = 1 - match.xPlayer;
    match.roundRecorded = false;
    this.tournamentGame = this.emptyGame();
    this.emitTournament();
    window.setTimeout(() => this.runTournamentComputerTurn(), 220);
  }

  runTournamentComputerTurn() {
    if (!this.tournament || this.currentMatch < 0 || this.tournamentGame.result) return;
    const participant = this.currentTournamentParticipant();
    if (participant < 0) return;
    const type = this.tournament.players[participant].type;
    if (type === "human") {
      this.emitTournament();
      return;
    }
    const difficulty = type === "easy" ? 0 : type === "medium" ? 1 : 2;
    const move = chooseMove(this.tournamentGame.cells, difficulty, this.tournamentGame.turn);
    if (move >= 0) this.applyMove(this.tournamentGame, move);
    if (this.tournamentGame.result) {
      this.finishTournamentGame();
    } else {
      this.emitTournament();
      window.setTimeout(() => this.runTournamentComputerTurn(), 280);
    }
  }

  requestTournamentState() { this.emitTournament(); }

  emitTournament() {
    if (!this.tournament) {
      this.tournamentChanged.emit({ started: false, matches: [], currentMatch: -1,
        cells: this.emptyGame().cells, message: "Создай турнир из восьми участников",
        activeGame: false, finished: false, champion: "", players: [] });
      return;
    }
    const players = this.tournament.players.map(player => ({
      name: player.name,
      type: ({ human: 0, easy: 1, medium: 2, hard: 3 })[player.type],
      typeLabel: ({ human: "Человек", easy: "Компьютер · легко",
        medium: "Компьютер · средне", hard: "Компьютер · сложно" })[player.type]
    }));
    const matches = this.tournament.matches.map((match, index) => ({
      index,
      round: index < 4 ? "Четвертьфинал" : index < 6 ? "Полуфинал" : "Финал",
      player0: match.player[0] >= 0 ? this.tournament.players[match.player[0]].name : "Ожидает",
      player1: match.player[1] >= 0 ? this.tournament.players[match.player[1]].name : "Ожидает",
      score0: match.wins[0], score1: match.wins[1], draws: match.draws, games: match.games,
      available: match.available, completed: match.completed,
      winner: match.winner >= 0 ? this.tournament.players[match.winner].name : "",
      active: this.currentMatch === index
    }));
    const activeMatch = this.currentMatch >= 0 ? this.tournament.matches[this.currentMatch] : null;
    const xName = activeMatch
      ? this.tournament.players[activeMatch.player[activeMatch.xPlayer]].name : "";
    const oName = activeMatch
      ? this.tournament.players[activeMatch.player[1 - activeMatch.xPlayer]].name : "";
    const score = activeMatch ? activeMatch.wins[0] + " : " + activeMatch.wins[1] : "";
    let message = "Выбери доступный матч в сетке";
    if (this.currentMatch >= 0) {
      if (this.tournamentGame.result === "D") message = "Ничья в партии. Начни следующую партию.";
      else if (this.tournamentGame.result) {
        const match = this.tournament.matches[this.currentMatch];
        const slot = this.tournamentGame.result === "X" ? match.xPlayer : 1 - match.xPlayer;
        message = "Победа: " + this.tournament.players[match.player[slot]].name;
      } else {
        message = "Ход: " + this.tournament.players[this.currentTournamentParticipant()].name;
      }
    } else if (this.tournament.champion >= 0) {
      message = "Чемпион турнира: " + this.tournament.players[this.tournament.champion].name;
    }
    this.tournamentChanged.emit({
      started: true, target: this.tournament.target, currentMatch: this.currentMatch,
      champion: this.tournament.champion >= 0 ? this.tournament.players[this.tournament.champion].name : "",
      xName, oName, score, players, matches, cells: this.tournamentGame.cells.slice(), message,
      finished: Boolean(this.tournamentGame.result), activeGame: this.currentMatch >= 0
    });
  }
}

function setBoard(root, cells, finished, clickHandler) {
  const buttons = root.querySelectorAll(".cell");
  buttons.forEach((button, index) => {
    const value = cells?.[index] || "";
    button.textContent = value === "X" ? "✕" : value === "O" ? "○" : "";
    button.classList.toggle("o", value === "O");
    button.disabled = Boolean(value) || Boolean(finished);
  });
}

function showState(state) {
  setBoard(document.getElementById("board"), state.cells, state.finished);
  document.getElementById("message").textContent = state.message || "";
  document.getElementById("games").textContent = state.games ?? 0;
  document.getElementById("wins").textContent = state.wins ?? 0;
  document.getElementById("draws").textContent = state.draws ?? 0;
  document.getElementById("losses").textContent = state.losses ?? 0;
  document.getElementById("mode").value = state.mode || "computer";
  document.getElementById("difficulty").value = String(state.difficulty ?? 1);
  document.getElementById("difficulty-wrap").hidden = state.mode !== "computer";
  const turnChip = document.getElementById("turn-chip");
  turnChip.textContent = state.finished ? "Партия завершена" :
    (state.message || "Игра началась");
}

function addMatchPlayer(container, name, score, winner) {
  const row = document.createElement("div");
  row.className = "match-player" + (winner ? " winner" : "");
  const player = document.createElement("span");
  player.textContent = name;
  const value = document.createElement("span");
  value.className = "match-score";
  value.textContent = score;
  row.append(player, value);
  container.append(row);
}

function renderMatch(match, state) {
  const card = document.createElement("article");
  card.className = "match-card" + (match.active ? " active" : "") +
    (match.completed ? " completed" : "");

  const top = document.createElement("div");
  top.className = "match-top";
  const title = document.createElement("span");
  title.textContent = match.round;
  const number = document.createElement("span");
  number.textContent = "МАТЧ " + (match.index + 1);
  top.append(title, number);
  card.append(top);

  addMatchPlayer(card, match.player0, match.score0, match.completed && match.winner === match.player0);
  addMatchPlayer(card, match.player1, match.score1, match.completed && match.winner === match.player1);

  const status = document.createElement("div");
  status.className = "match-status";
  status.textContent = match.completed ? "Победитель: " + match.winner :
    match.available ? (match.active ? "Матч проводится" : "Матч доступен") : "Ожидает участников";
  card.append(status);

  const action = document.createElement("button");
  action.className = "match-action";
  action.type = "button";

  if (match.active) {
    action.textContent = "Матч проводится";
    action.disabled = true;
  } else if (match.completed) {
    action.textContent = "Матч завершён";
    action.disabled = true;
  } else if (match.available && state.currentMatch < 0) {
    action.textContent = "Начать матч";
    action.addEventListener("click", () => game.startTournamentMatch(match.index));
  } else {
    action.textContent = "Ожидание участников";
    action.disabled = true;
  }

  card.append(action);
  return card;
}

function showTournamentState(state) {
  const bracketPanel = document.getElementById("bracket-panel");
  const gamePanel = document.getElementById("tournament-game");
  bracketPanel.hidden = !state.started;
  gamePanel.hidden = !state.activeGame;
  document.getElementById("next-tournament-game").hidden = !state.activeGame || !state.finished;

  if (!state.started) {
    document.getElementById("bracket-summary").textContent = "Турнир ещё не создан";
    return;
  }

  const roundTargets = [
    ["quarterfinals", state.matches.filter(match => match.index < 4)],
    ["semifinals", state.matches.filter(match => match.index >= 4 && match.index < 6)],
    ["finals", state.matches.filter(match => match.index === 6)]
  ];
  roundTargets.forEach(([id, matches]) => {
    const container = document.getElementById(id);
    container.replaceChildren(...matches.map(match => renderMatch(match, state)));
  });

  const completed = state.matches.filter(match => match.completed).length;
  document.getElementById("bracket-summary").textContent =
    completed + " / 7 матчей завершено · до " + state.target + " побед";
  const champion = document.getElementById("champion-banner");
  champion.hidden = !state.champion;
  champion.textContent = state.champion ? "🏆 Чемпион турнира — " + state.champion : "";

  if (state.activeGame) {
    setBoard(document.getElementById("tournament-board"), state.cells, state.finished);
    document.getElementById("tournament-message").textContent = state.message || "";
    document.getElementById("tournament-score").textContent = "Счёт: " + (state.score || "0 : 0");
    const players = document.getElementById("match-players");
    players.replaceChildren();
    const left = document.createElement("span");
    const leftMark = document.createElement("strong");
    leftMark.textContent = "X";
    left.append(leftMark, document.createTextNode(" — " + (state.xName || "")));
    const right = document.createElement("span");
    const rightMark = document.createElement("strong");
    rightMark.textContent = "O";
    right.append(rightMark, document.createTextNode(" — " + (state.oName || "")));
    players.append(left, right);
  }
}

function buildParticipantForm() {
  const grid = document.getElementById("participant-grid");
  for (let index = 0; index < 8; index++) {
    const row = document.createElement("div");
    row.className = "participant-row";

    const number = document.createElement("span");
    number.className = "participant-number";
    number.textContent = String(index + 1);

    const name = document.createElement("input");
    name.type = "text";
    name.maxLength = 28;
    name.value = "Участник " + (index + 1);
    name.setAttribute("aria-label", "Имя участника " + (index + 1));
    name.dataset.playerName = String(index);

    const type = document.createElement("select");
    type.setAttribute("aria-label", "Тип участника " + (index + 1));
    type.dataset.playerType = String(index);
    [
      ["human", "Человек"],
      ["easy", "Компьютер · легко"],
      ["medium", "Компьютер · средне"],
      ["hard", "Компьютер · сложно"]
    ].forEach(([value, label]) => {
      const option = document.createElement("option");
      option.value = value;
      option.textContent = label;
      type.append(option);
    });

    row.append(number, name, type);
    grid.append(row);
  }
}

function connect() {
  const status = document.getElementById("connection-status");
  if (typeof QWebChannel !== "undefined" && window.qt?.webChannelTransport) {
    new QWebChannel(qt.webChannelTransport, channel => {
      game = channel.objects.game;
      game.stateChanged.connect(showState);
      game.tournamentChanged.connect(showTournamentState);
      status.textContent = "Подключено к C++ / Qt";
      game.newGame();
      game.requestTournamentState();
    });
    return;
  }

  game = new BrowserGameController();
  game.stateChanged.connect(showState);
  game.tournamentChanged.connect(showTournamentState);
  status.textContent = "Локальный предпросмотр в браузере";
  status.classList.add("warning");
  game.newGame();
  game.requestTournamentState();
}

document.addEventListener("DOMContentLoaded", () => {
  buildParticipantForm();

  document.querySelectorAll(".tab").forEach(button => {
    button.addEventListener("click", () => {
      document.querySelectorAll(".tab").forEach(tab => tab.classList.toggle("active", tab === button));
      document.querySelectorAll("#game-page, #tournament-page").forEach(section => {
        section.hidden = section.id !== button.dataset.tab;
      });
      if (button.dataset.tab === "tournament" && game) game.requestTournamentState();
    });
  });

  document.querySelectorAll("#board .cell").forEach(button => {
    button.addEventListener("click", () => game && game.playCell(Number(button.dataset.cell)));
  });
  document.querySelectorAll("#tournament-board .cell").forEach(button => {
    button.addEventListener("click", () => game && game.playTournamentCell(Number(button.dataset.tournamentCell)));
  });

  document.getElementById("new-game").addEventListener("click", () => game && game.newGame());
  document.getElementById("mode").addEventListener("change", event => game && game.setMode(event.target.value));
  document.getElementById("difficulty").addEventListener("change", event => game && game.setDifficulty(Number(event.target.value)));

  document.getElementById("next-tournament-game").addEventListener("click", () => {
    if (game) game.nextTournamentGame();
  });

  document.getElementById("create-tournament").addEventListener("click", () => {
    if (!game) return;
    const participants = Array.from({ length: 8 }, (_, index) => ({
      name: document.querySelector('[data-player-name="' + index + '"]').value.trim() || ("Участник " + (index + 1)),
      type: document.querySelector('[data-player-type="' + index + '"]').value
    }));
    game.createTournament(participants, Number(document.getElementById("series-target").value));
  });

  connect();
});
