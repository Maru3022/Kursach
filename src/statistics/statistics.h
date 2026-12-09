#pragma once
#include <string>

// Счётчики, которые сохраняются между запусками программы.
// Для текущего интерфейса используются games, wins, losses и draws.
// Остальные поля оставлены для совместимости с прежней турнирной статистикой.
struct Statistics {
    int games = 0;
    int wins = 0;
    int losses = 0;
    int draws = 0;
    int tournaments = 0;
    int tournamentWins = 0;
    int tournamentLosses = 0;
};

// Загружает статистику из текстового файла по указанному пути.
// Возвращает false при отсутствии файла или неверном/повреждённом формате.
// В случае ошибки передаёт в statistics нулевые значения.
bool loadStatistics(const std::string &path, Statistics &statistics);

// Перезаписывает файл актуальными счётчиками. Возвращает false,
// если файл не удалось создать или записать.
bool saveStatistics(const std::string &path, const Statistics &statistics);
