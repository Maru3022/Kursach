#pragma once
#include <string>

struct Statistics {
    int games = 0;
    int wins = 0;
    int losses = 0;
    int draws = 0;
    int tournaments = 0;
    // Эти поля сохранены для совместимости с существующими файлами статистики.
    int tournamentWins = 0;
    int tournamentLosses = 0;
};

bool loadStatistics(const std::string &path, Statistics &statistics);
bool saveStatistics(const std::string &path, const Statistics &statistics);
