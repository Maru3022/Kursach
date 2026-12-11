#include "game_controller.h"
#include "computer.h"
#include <QDir>
#include <QJsonArray>
#include <QJsonObject>
#include <QStandardPaths>
#include <QTimer>
#include <QVariantMap>
#include <cstdlib>

using namespace std;

namespace {
PlayerType participantType(const QVariant &value) {
    bool ok = false;
    const int numeric = value.toInt(&ok);
    if (ok && numeric >= 0 && numeric <= 3) {
        return static_cast<PlayerType>(numeric);
    }

    const QString type = value.toString().trimmed().toLower();
    if (type == "easy" || type == "1") return PlayerType::Easy;
    if (type == "medium" || type == "2") return PlayerType::Medium;
    if (type == "hard" || type == "3") return PlayerType::Hard;
    return PlayerType::Human;
}

QString typeLabel(PlayerType type) {
    switch (type) {
    case PlayerType::Easy: return "Компьютер · легко";
    case PlayerType::Medium: return "Компьютер · средне";
    case PlayerType::Hard: return "Компьютер · сложно";
    case PlayerType::Human:
    default: return "Человек";
    }
}
}

GameController::GameController(QObject *parent) : QObject(parent) {
    const QString folder = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(folder);
    statisticsPath_ = folder + "/statistics.txt";
    tournamentPath_ = folder + "/tournament.txt";
    loadStatistics(statisticsPath_.toStdString(), statistics_);
    if (loadChampionship(tournamentPath_.toStdString(), championship_) &&
        championship_.currentMatch >= 0) {
        const int active = championship_.currentMatch;
        if (championship_.matches[active].series.roundRecorded &&
            !championship_.matches[active].completed) {
            nextBracketGame(championship_, active);
            saveChampionship(tournamentPath_.toStdString(), championship_);
        } else {
            championship_.currentMatch = -1;
        }
    }
    resetGame(game_);
    resetGame(tournamentGame_);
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

void GameController::createTournament(const QVariantList &participants, int target) {
    if (participants.size() != 8 ||
        (target != 1 && target != 3 && target != 5 && target != 7)) {
        return;
    }

    array<Participant, 8> players{};
    for (int index = 0; index < 8; ++index) {
        const QVariantMap participant = participants[index].toMap();
        QString name = participant.value("name").toString().trimmed();
        if (name.isEmpty()) name = QString("Участник %1").arg(index + 1);
        players[index].name = name.toStdString();
        players[index].type = participantType(participant.value("type"));
    }

    createChampionship(championship_, players, target);
    resetGame(tournamentGame_);
    saveChampionship(tournamentPath_.toStdString(), championship_);
    emitTournamentState();
}

void GameController::startTournamentMatch(int matchIndex) {
    if (!startBracketMatch(championship_, matchIndex)) return;
    resetGame(tournamentGame_);
    emitTournamentState();
    QTimer::singleShot(180, this, [this]() { runTournamentComputerTurn(); });
}

int GameController::currentTournamentParticipant() const {
    if (championship_.currentMatch < 0 || championship_.currentMatch >= 7) return -1;
    const BracketMatch &match = championship_.matches[championship_.currentMatch];
    const MatchSeries &series = match.series;
    const int slot = tournamentGame_.turn == 'X' ? series.xPlayer : 1 - series.xPlayer;
    return match.player[slot];
}

void GameController::playTournamentCell(int index) {
    if (index < 0 || index >= 9 || championship_.currentMatch < 0 ||
        tournamentGame_.result != ' ') {
        return;
    }
    const int participantIndex = currentTournamentParticipant();
    if (participantIndex < 0 ||
        championship_.players[participantIndex].type != PlayerType::Human) {
        return;
    }
    if (!play(tournamentGame_, index / 3, index % 3)) return;

    if (tournamentGame_.result != ' ') {
        finishTournamentGame();
    } else {
        emitTournamentState();
        QTimer::singleShot(180, this, [this]() { runTournamentComputerTurn(); });
    }
}

void GameController::finishTournamentGame() {
    const int matchIndex = championship_.currentMatch;
    if (matchIndex < 0) return;
    recordBracketGame(championship_, matchIndex, tournamentGame_.result);
    saveChampionship(tournamentPath_.toStdString(), championship_);
    emitTournamentState();
}

void GameController::nextTournamentGame() {
    const int matchIndex = championship_.currentMatch;
    if (matchIndex < 0 || !nextBracketGame(championship_, matchIndex)) return;
    resetGame(tournamentGame_);
    saveChampionship(tournamentPath_.toStdString(), championship_);
    emitTournamentState();
    QTimer::singleShot(180, this, [this]() { runTournamentComputerTurn(); });
}

void GameController::runTournamentComputerTurn() {
    const int participantIndex = currentTournamentParticipant();
    if (participantIndex < 0 || tournamentGame_.result != ' ') return;

    const PlayerType type = championship_.players[participantIndex].type;
    if (type == PlayerType::Human) {
        emitTournamentState();
        return;
    }

    const int difficulty = static_cast<int>(type) - 1;
    const char mark = tournamentGame_.turn;
    const Move move = getComputerMove(tournamentGame_.board, difficulty, mark, other(mark));
    if (move.row < 0 || !play(tournamentGame_, move.row, move.column)) {
        emitTournamentState();
        return;
    }

    if (tournamentGame_.result != ' ') {
        finishTournamentGame();
        return;
    }

    emitTournamentState();
    QTimer::singleShot(220, this, [this]() { runTournamentComputerTurn(); });
}

void GameController::requestTournamentState() {
    emitTournamentState();
}

void GameController::emitTournamentState() {
    QJsonArray players;
    for (const Participant &participant : championship_.players) {
        players.append(QJsonObject{
            {"name", QString::fromStdString(participant.name)},
            {"type", static_cast<int>(participant.type)},
            {"typeLabel", typeLabel(participant.type)}
        });
    }

    QJsonArray matches;
    for (int index = 0; index < 7; ++index) {
        const BracketMatch &match = championship_.matches[index];
        const QString player0 = match.player[0] >= 0
            ? QString::fromStdString(championship_.players[match.player[0]].name) : "Ожидает";
        const QString player1 = match.player[1] >= 0
            ? QString::fromStdString(championship_.players[match.player[1]].name) : "Ожидает";
        const QString winner = match.winner >= 0
            ? QString::fromStdString(championship_.players[match.winner].name) : QString();
        const QString round = index < 4 ? "Четвертьфинал" : index < 6 ? "Полуфинал" : "Финал";
        matches.append(QJsonObject{
            {"index", index},
            {"round", round},
            {"player0", player0},
            {"player1", player1},
            {"score0", match.series.wins[0]},
            {"score1", match.series.wins[1]},
            {"draws", match.series.draws},
            {"games", match.series.games},
            {"available", match.available},
            {"completed", match.completed},
            {"winner", winner},
            {"active", championship_.currentMatch == index}
        });
    }

    QJsonArray cells;
    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 3; ++column) {
            const char mark = tournamentGame_.board[row][column];
            cells.append(mark == ' ' ? QString() : QString(QChar::fromLatin1(mark)));
        }
    }

    QString message = "Выберите матч в сетке";
    if (championship_.currentMatch >= 0) {
        if (tournamentGame_.result == 'D') message = "Ничья в партии. Начните следующую партию.";
        else if (tournamentGame_.result == 'X' || tournamentGame_.result == 'O') {
            const int winnerSlot = tournamentGame_.result == 'X'
                ? championship_.matches[championship_.currentMatch].series.xPlayer
                : 1 - championship_.matches[championship_.currentMatch].series.xPlayer;
            const int winnerIndex = championship_.matches[championship_.currentMatch].player[winnerSlot];
            message = QString("Победа: %1").arg(
                QString::fromStdString(championship_.players[winnerIndex].name));
        } else {
            const int participantIndex = currentTournamentParticipant();
            message = QString("Ход: %1").arg(
                QString::fromStdString(championship_.players[participantIndex].name));
        }
    } else if (championship_.champion >= 0) {
        message = QString("Чемпион турнира: %1").arg(
            QString::fromStdString(championship_.players[championship_.champion].name));
    }

    const QString champion = championship_.champion >= 0
        ? QString::fromStdString(championship_.players[championship_.champion].name) : QString();

    QString xName;
    QString oName;
    QString score;
    if (championship_.currentMatch >= 0) {
        const BracketMatch &active = championship_.matches[championship_.currentMatch];
        xName = QString::fromStdString(
            championship_.players[active.player[active.series.xPlayer]].name);
        oName = QString::fromStdString(
            championship_.players[active.player[1 - active.series.xPlayer]].name);
        score = QString("%1 : %2").arg(active.series.wins[0]).arg(active.series.wins[1]);
    }

    emit tournamentChanged(QJsonObject{
        {"started", championship_.started},
        {"target", championship_.target},
        {"currentMatch", championship_.currentMatch},
        {"champion", champion},
        {"xName", xName},
        {"oName", oName},
        {"score", score},
        {"players", players},
        {"matches", matches},
        {"cells", cells},
        {"message", message},
        {"finished", tournamentGame_.result != ' '},
        {"activeGame", championship_.currentMatch >= 0}
    });
}
