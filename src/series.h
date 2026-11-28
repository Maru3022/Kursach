#pragma once

// Серия заканчивается, когда один участник набрал target побед.
struct MatchSeries {
    int target = 1;
    int wins[2] = {0, 0};
    int draws = 0;
    int games = 0;
    int xPlayer = 0; // Индекс участника, который сейчас играет крестиками.
    bool roundRecorded = false;
    bool finished = false;
};

void resetSeries(MatchSeries &series, int target);
bool recordGame(MatchSeries &series, char result);
bool prepareNextGame(MatchSeries &series);
int seriesWinner(const MatchSeries &series);
