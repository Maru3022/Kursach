#pragma once
#include "game.h"
#include "statistics.h"
#include "tournament.h"
#include <QObject>
#include <QJsonObject>
#include <QString>
#include <QVariantList>

class GameController : public QObject {
    Q_OBJECT
public:
    explicit GameController(QObject *parent = nullptr);

    Q_INVOKABLE void newGame();
    Q_INVOKABLE void setMode(const QString &mode);
    Q_INVOKABLE void setDifficulty(int difficulty);
    Q_INVOKABLE void playCell(int index);

    // Tournament API exposed through Qt WebChannel.
    // Each participant is an object: { name: string, type: human|easy|medium|hard }.
    Q_INVOKABLE void createTournament(const QVariantList &participants, int target);
    Q_INVOKABLE void startTournamentMatch(int matchIndex);
    Q_INVOKABLE void playTournamentCell(int index);
    Q_INVOKABLE void nextTournamentGame();
    Q_INVOKABLE void requestTournamentState();

signals:
    void stateChanged(const QJsonObject &state);
    void tournamentChanged(const QJsonObject &state);

private:
    void computerMove();
    void finishGame();
    void saveStats();
    QJsonObject state() const;

    void emitTournamentState();
    void runTournamentComputerTurn();
    void finishTournamentGame();
    int currentTournamentParticipant() const;

    Game game_{};
    bool againstComputer_ = true;
    int difficulty_ = 1;
    Statistics statistics_{};
    QString statisticsPath_;

    Championship championship_{};
    Game tournamentGame_{};
    QString tournamentPath_;
};
