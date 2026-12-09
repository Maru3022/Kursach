#pragma once
#include "game.h"
#include "statistics.h"
#include <QObject>
#include <QStringList>

class GameController : public QObject {
    Q_OBJECT
    Q_PROPERTY(QStringList cells READ cells NOTIFY gameChanged)
    Q_PROPERTY(QString status READ status NOTIFY gameChanged)
    Q_PROPERTY(bool finished READ finished NOTIFY gameChanged)
    Q_PROPERTY(bool againstComputer READ againstComputer WRITE setAgainstComputer NOTIFY settingsChanged)
    Q_PROPERTY(int difficulty READ difficulty WRITE setDifficulty NOTIFY settingsChanged)
    Q_PROPERTY(int games READ games NOTIFY statisticsChanged)
    Q_PROPERTY(int wins READ wins NOTIFY statisticsChanged)
    Q_PROPERTY(int draws READ draws NOTIFY statisticsChanged)
    Q_PROPERTY(int losses READ losses NOTIFY statisticsChanged)
public:
    explicit GameController(QObject *parent = nullptr);
    QStringList cells() const;
    QString status() const;
    bool finished() const;
    bool againstComputer() const;
    void setAgainstComputer(bool value);
    int difficulty() const;
    void setDifficulty(int value);
    int games() const;
    int wins() const;
    int draws() const;
    int losses() const;
    Q_INVOKABLE void newGame();
    Q_INVOKABLE void playCell(int index);
signals:
    void gameChanged();
    void settingsChanged();
    void statisticsChanged();
private:
    void makeComputerMove();
    void updateStatistics();
    void saveStatistics();
    Game game_{};
    bool againstComputer_ = true;
    int difficulty_ = 1;
    Statistics statistics_{};
    QString statisticsPath_;
};