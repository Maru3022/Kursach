#pragma once
#include "game.h"
#include "statistics.h"
#include <QObject>
#include <QJsonObject>
#include <QString>

// Контроллер — связующее звено между HTML/JavaScript и чистой игровой логикой.
// Q_INVOKABLE позволяет вызывать методы из JavaScript через Qt WebChannel.
// Сигнал stateChanged отправляет интерфейсу новое состояние в формате JSON.
class GameController : public QObject {
    Q_OBJECT
public:
    explicit GameController(QObject *parent = nullptr);

    // Начинает новую партию и отправляет обновлённое состояние в интерфейс.
    Q_INVOKABLE void newGame();

    // Переключает режим: "human" — два человека, любое другое значение — против ИИ.
    Q_INVOKABLE void setMode(const QString &mode);

    // Устанавливает сложность ИИ: 0 — легко, 1 — средне, 2 — сложно.
    // Другие значения игнорируются.
    Q_INVOKABLE void setDifficulty(int difficulty);

    // Выполняет ход в клетку с индексом 0..8 (слева направо, сверху вниз).
    // Некорректные индексы и ходы после окончания игры игнорируются.
    Q_INVOKABLE void playCell(int index);

signals:
    // Новое состояние доски, сообщения, режима и статистики для JavaScript.
    void stateChanged(const QJsonObject &state);

private:
    // Делает ответный ход компьютера, если выбран режим против ИИ.
    void computerMove();

    // Учитывает завершившуюся партию и сохраняет статистику.
    void finishGame();

    // Записывает статистику в файл.
    void saveStats();

    // Собирает актуальное состояние игры в JSON-объект для интерфейса.
    QJsonObject state() const;

    Game game_{};
    bool againstComputer_ = true;
    int difficulty_ = 1;
    Statistics statistics_{};
    QString statisticsPath_;
};
