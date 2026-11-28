#include "interface.h"
#include "ui.h"
#include "computer.h"

void Application::drawBracket() {
    label("ТУРНИРНАЯ СЕТКА", 42, 98, 27);
    label("ЧЕТВЕРТЬФИНАЛ", 80, 122, 16, MUTED);
    label("ПОЛУФИНАЛ", 570, 122, 16, MUTED);
    label("ФИНАЛ", 1050, 122, 16, MUTED);
    drawConnections();
    int clicked = -1;
    for (int i = 0; i < 7; i++) {
        if (drawMatchCard(championship, i)) {
            clicked = i;
        }
    }
    if (clicked >= 0) {
        beginMatch(clicked);
    }
    if (championship.champion >= 0) {
        Rectangle championBounds = {850, 520, 375, 78};
        DrawRectangleRounded(championBounds, .12f, 8, Color{27, 78, 66, 255});
        centered("ЧЕМПИОН: " + championship.players[championship.champion].name, championBounds, 22,
                 GREEN);
    }
    int next = nextAvailableMatch(championship);
    if (next >= 0 && button("Начать следующий матч", {470, 680, 340, 52})) {
        beginMatch(next);
    }
    if (championship.currentMatch >= 0 && button("Вернуться к матчу", {470, 680, 340, 52})) {
        matchIndex = championship.currentMatch;
        mode = Mode::Tournament;
        screen = Screen::Game;
    }
    if (button("Новый турнир", {42, 680, 250, 52})) {
        hasSave = false;
        screen = Screen::TournamentSetup;
    }
    if (button("Главное меню", {980, 680, 250, 52})) {
        confirmExit = true;
    }
}

void Application::drawGame() {

    MatchSeries *currentSeries = mode == Mode::Series ? &series : nullptr;
    int xPlayer = quickXPlayer;
    if (mode == Mode::Series) {
        xPlayer = series.xPlayer;
    }
    if (mode == Mode::Tournament) {
        BracketMatch &match = championship.matches[matchIndex];
        duel[0] = championship.players[match.player[0]];
        duel[1] = championship.players[match.player[1]];
        currentSeries = &match.series;
        xPlayer = match.series.xPlayer;
    }
    int currentPlayer = game.turn == 'X' ? xPlayer : 1 - xPlayer;
    bool computerTurn = duel[currentPlayer].type != PlayerType::Human && game.result == ' ';
    if (computerTurn && GetTime() - lastMoveTime > .55) {
        Move move = getComputerMove(game.board, computerDifficulty(duel[currentPlayer].type),
                                    game.turn, other(game.turn));
        if (play(game, move.row, move.column)) {
            lastMoveTime = GetTime();
        }
    }
    drawBoard(game, !computerTurn && game.result == ' ', {75, 170, 450, 450});
    label(duel[xPlayer].name + "  —  X", 610, 175, 25, BLUE);
    label(duel[1 - xPlayer].name + "  —  O", 610, 220, 25, ORANGE);
    if (currentSeries) {
        label("Счёт серии: " + std::to_string(currentSeries->wins[0]) + " : " +
                  std::to_string(currentSeries->wins[1]),
              610, 292, 28);
        label("Ничьи: " + std::to_string(currentSeries->draws) +
                  " · цель: " + std::to_string(currentSeries->target),
              610, 332, 19, MUTED);
    }
    std::string status;
    if (game.result == ' ') {
        status = "Ход: " + duel[currentPlayer].name;
    } else if (game.result == 'D') {
        status = "Ничья";
    } else {
        int winner = xPlayer;
        if (game.result == 'O') {
            winner = 1 - xPlayer;
        }
        status = "Победил: " + duel[winner].name;
    }
    if (currentSeries && currentSeries->finished) {
        status = "Серия выиграна: " + duel[seriesWinner(*currentSeries)].name;
    }
    label(status, 610, 400, 25, game.result == ' ' ? TEXT : GREEN);
    recordRoundResult(xPlayer);
    if (game.result != ' ') {
        bool seriesFinished = currentSeries && currentSeries->finished;
        if (!seriesFinished &&
            button(currentSeries ? "Следующая партия" : "Новая партия", {610, 480, 330, 52})) {
            if (currentSeries) {
                if (mode == Mode::Tournament) {
                    nextBracketGame(championship, matchIndex);
                } else {
                    prepareNextGame(series);
                }
            }
            resetRound();
        }
        if (seriesFinished &&
            button(mode == Mode::Tournament ? "К сетке" : "Завершить серию", {610, 480, 330, 52})) {
            screen = mode == Mode::Tournament ? Screen::Bracket : Screen::Menu;
        }
    }
    if (mode == Mode::Tournament && button("Посмотреть сетку", {610, 550, 330, 52})) {
        screen = Screen::Bracket;
    }
    if (mode != Mode::Tournament && button("Главное меню", {610, 620, 330, 52})) {
        screen = Screen::Menu;
    }
}

void Application::recordRoundResult(int xPlayer) {
    if (game.result != ' ' && !resultRecorded) {
        resultRecorded = true;
        if (mode == Mode::Tournament) {
            recordBracketGame(championship, matchIndex, game.result);
            if (matchIndex == 6 && championship.champion >= 0) {
                ++statistics.tournaments;
                saveStatistics((saveDirectory / "statistics.txt").string(), statistics);
            }
            saveChampionship((saveDirectory / "tournament.txt").string(), championship);
        } else if (mode == Mode::Series) {
            recordGame(series, game.result);
        } else {
            statistics.games++;
            if (game.result == 'D') {
                statistics.draws++;
            } else if ((game.result == 'X' ? xPlayer : 1 - xPlayer) == 0) {
                statistics.wins++;
            } else {
                statistics.losses++;
            }
            saveStatistics((saveDirectory / "statistics.txt").string(), statistics);
        }
    }
}
