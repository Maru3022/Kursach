#pragma once
#include "series.h"
#include <array>
#include <string>

enum class PlayerType { Human = 0, Easy = 1, Medium = 2, Hard = 3 };

struct Participant {
    std::string name;
    PlayerType type = PlayerType::Human;
};

struct BracketMatch {
    int player[2] = {-1, -1}; // Индексы в Championship::players; -1 — ещё неизвестен.
    MatchSeries series;
    bool available = false;
    bool completed = false;
    int winner = -1;
};

struct Championship {
    std::array<Participant, 8> players{};
    std::array<BracketMatch, 7> matches{};
    int target = 1;
    int currentMatch = -1;
    int champion = -1;
    bool started = false;
};

void createChampionship(Championship &championship, const std::array<Participant, 8> &players,
                        int target);
bool startBracketMatch(Championship &championship, int matchIndex);
bool recordBracketGame(Championship &championship, int matchIndex, char result);
bool nextBracketGame(Championship &championship, int matchIndex);
int nextAvailableMatch(const Championship &championship);

// Реализация работы с файлами находится в tournament_storage.cpp.
bool saveChampionship(const std::string &path, const Championship &championship);
bool loadChampionship(const std::string &path, Championship &championship);
