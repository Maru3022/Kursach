#include "game_controller.h"
#include "computer.h"
#include <QDir>
#include <QJsonArray>
#include <QStandardPaths>
#include <cstdlib>

using namespace std;

GameController::GameController(QObject *parent) : QObject(parent) {
    const QString folder = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(folder);
    statisticsPath_ = folder + "/statistics.txt";
    loadStatistics(statisticsPath_.toStdString(), statistics_);
    resetGame(game_);
}

QJsonObject GameController::state() const {
    QJsonArray cells;
    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 3; ++column) {
            const char mark = game_.board[row][column];
            cells.append(mark == ' ' ? QString() : QString(QChar::fromLatin1(mark)));
        }
    }

    QString message;
    if (game_.result == 'D') message = "Ничья";
    else if (game_.result == 'X' || game_.result == 'O')
        message = QString("Победили %1").arg(game_.result);
    else if (againstComputer_ && game_.turn == 'O') message = "Ход компьютера";
    else message = QString("Ход %1").arg(game_.turn);

    return {
        {"cells", cells},
        {"message", message},
        {"finished", game_.result != ' '},
        {"mode", againstComputer_ ? "computer" : "human"},
        {"difficulty", difficulty_},
        {"games", statistics_.games},
        {"wins", statistics_.wins},
        {"draws", statistics_.draws},
        {"losses", statistics_.losses}
    };
}

void GameController::newGame() {
    resetGame(game_);
    emit stateChanged(state());
}

void GameController::setMode(const QString &mode) {
    againstComputer_ = mode != "human";
    newGame();
}

void GameController::setDifficulty(int difficulty) {
    if (difficulty < 0 || difficulty > 2) return;
    difficulty_ = difficulty;
    emit stateChanged(state());
}

void GameController::playCell(int index) {
    if (index < 0 || index >= 9 || game_.result != ' ') return;
    if (againstComputer_ && game_.turn == 'O') return;
    if (!play(game_, index / 3, index % 3)) return;

    if (game_.result != ' ') {
        finishGame();
    } else if (againstComputer_) {
        computerMove();
    }
    emit stateChanged(state());
}

void GameController::computerMove() {
    const Move move = getComputerMove(game_.board, difficulty_, 'O', 'X');
    if (move.row >= 0) play(game_, move.row, move.column);
    if (game_.result != ' ') finishGame();
}

void GameController::finishGame() {
    ++statistics_.games;
    if (game_.result == 'D') ++statistics_.draws;
    else if (game_.result == 'X') ++statistics_.wins;
    else ++statistics_.losses;
    saveStats();
}

void GameController::saveStats() {
    ::saveStatistics(statisticsPath_.toStdString(), statistics_);
}
