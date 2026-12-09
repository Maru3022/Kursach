#pragma once
#include "series.h"
#include <array>
#include <string>

// Тип участника турнира: человек или компьютер выбранной сложности.
enum class PlayerType { Human = 0, Easy = 1, Medium = 2, Hard = 3 };

// Участник сетки. Имя нужно для отображения, type определяет тип игрока.
struct Participant {
    std::string name;
    PlayerType type = PlayerType::Human;
};

// Один матч турнирной сетки. player содержит индексы участников в массиве
// Championship::players; -1 означает, что участник ещё не определён.
struct BracketMatch {
    int player[2] = {-1, -1};
    MatchSeries series;             // Счёт серии внутри этого матча.
    bool available = false;         // Оба участника определены и матч можно начать.
    bool completed = false;         // Серия завершена.
    int winner = -1;                // Индекс победителя в общем массиве участников.
};

// Турнир на 8 участников: 4 четвертьфинала, 2 полуфинала и финал.
struct Championship {
    std::array<Participant, 8> players{};
    std::array<BracketMatch, 7> matches{};
    int target = 1;                 // Число побед для победы в каждом матче.
    int currentMatch = -1;          // Индекс матча, который сейчас проводится.
    int champion = -1;              // Индекс победителя всего турнира.
    bool started = false;
};

// Создаёт новую сетку и назначает участников в первые четыре матча.
// target — допустимое количество побед в серии (1, 3, 5 или 7).
void createChampionship(Championship &championship, const std::array<Participant, 8> &players,
                        int target);

// Помечает доступный матч как текущий. Одновременно можно проводить только один матч.
bool startBracketMatch(Championship &championship, int matchIndex);

// Учитывает результат партии в текущем матче. Когда серия завершена,
// победитель автоматически переводится в следующий раунд.
bool recordBracketGame(Championship &championship, int matchIndex, char result);

// Переключает серию на следующую партию, если матч ещё не завершён.
bool nextBracketGame(Championship &championship, int matchIndex);

// Возвращает индекс первого доступного незавершённого матча или -1.
int nextAvailableMatch(const Championship &championship);

// Сохранение/загрузка состояния турнира в текстовый файл.
// Реализация находится в tournament_storage.cpp.
bool saveChampionship(const std::string &path, const Championship &championship);
bool loadChampionship(const std::string &path, Championship &championship);
