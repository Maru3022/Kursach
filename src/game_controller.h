#pragma once
#include "game.h"
#include "statistics.h"
#include <QObject>
#include <QJsonObject>
#include <QString>

class GameController : public QObject {
    Q_OBJECT
public:
    explicit GameController(QObject *parent = nullptr);

    Q_INVOKABLE void newGame();
    Q_INVOKABLE void setMode(const QString &mode);
    Q_INVOKABLE void setDifficulty(int difficulty);
    Q_INVOKABLE void playCell(int index);

signals:
    void stateChanged(const QJsonObject &state);

private:
    void computerMove();
    void finishGame();
    void saveStats();
    QJsonObject state() const;

    Game game_{};
    bool againstComputer_ = true;
    int difficulty_ = 1;
    Statistics statistics_{};
    QString statisticsPath_;
};
