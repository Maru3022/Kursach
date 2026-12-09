#include "game_controller.h"
#include "computer.h"
#include <QDir>
#include <QStandardPaths>
#include <cstdlib>

GameController::GameController(QObject *parent) : QObject(parent) {
    // Сохраняем статистику в стандартной папке данных пользователя.
    const QString folder = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(folder);
    statisticsPath_ = folder + "/statistics.txt";
    loadStatistics(statisticsPath_.toStdString(), statistics_);
    resetGame(game_);
}

QStringList GameController::cells() const {
    QStringList result;
    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 3; ++column) {
            const char mark = game_.board[row][column];
            result.append(mark == ' ' ? QString() : QString(QChar::fromLatin1(mark)));
        }
    }
    return result;
}

QString GameController::status() const {
    if (game_.result == 'D') return "Ничья";
    if (game_.result == 'X' || game_.result == 'O')
        return QString("Победили %1").arg(game_.result);
    if (againstComputer_ && game_.turn == 'O') return "Компьютер думает…";
    return QString("Ход %1").arg(game_.turn);
}

bool GameController::finished() const { return game_.result != ' '; }
bool GameController::againstComputer() const { return againstComputer_; }

void GameController::setAgainstComputer(bool value) {
    if (againstComputer_ == value) return;
    againstComputer_ = value;
    emit settingsChanged();
    emit gameChanged();
}

int GameController::difficulty() const { return difficulty_; }

void GameController::setDifficulty(int value) {
    if (value < 0 || value > 2 || difficulty_ == value) return;
    difficulty_ = value;
    emit settingsChanged();
}

int GameController::games() const { return statistics_.games; }
int GameController::wins() const { return statistics_.wins; }
int GameController::draws() const { return statistics_.draws; }
int GameController::losses() const { return statistics_.losses; }

void GameController::newGame() {
    resetGame(game_);
    emit gameChanged();
}

void GameController::playCell(int index) {
    if (index < 0 || index >= 9 || finished()) return;
    if (againstComputer_ && game_.turn == 'O') return;
    if (!play(game_, index / 3, index % 3)) return;

    if (finished()) {
        updateStatistics();
        saveStatistics();
    } else if (againstComputer_) {
        makeComputerMove();
    }
    emit gameChanged();
}

void GameController::makeComputerMove() {
    const Move move = getComputerMove(game_.board, difficulty_, 'O', 'X');
    if (move.row >= 0) play(game_, move.row, move.column);
    if (finished()) {
        updateStatistics();
        saveStatistics();
    }
}

void GameController::updateStatistics() {
    ++statistics_.games;
    if (game_.result == 'D') ++statistics_.draws;
    else if (game_.result == 'X') ++statistics_.wins;
    else ++statistics_.losses;
    emit statisticsChanged();
}

void GameController::saveStatistics() {
    ::saveStatistics(statisticsPath_.toStdString(), statistics_);
}