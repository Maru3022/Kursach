#include "series.h"

using namespace std;

void resetSeries(MatchSeries &series, int target) {
    series = MatchSeries{};
    if (target == 3 || target == 5 || target == 7) {
        series.target = target;
    }
}

bool recordGame(MatchSeries &series, char result) {
    if (series.roundRecorded || series.finished) {
        return false;
    }
    if (result != 'X' && result != 'O' && result != 'D') {
        return false;
    }
    // Экран обновляется 60 раз в секунду: результат нужно записать только один раз.
    series.roundRecorded = true;
    series.games++;
    if (result == 'D') {
        series.draws++;
    } else {
        int winner = series.xPlayer;
        if (result == 'O') {
            winner = 1 - series.xPlayer;
        }
        series.wins[winner]++;
    }
    series.finished = series.wins[0] >= series.target || series.wins[1] >= series.target;
    return true;
}

bool prepareNextGame(MatchSeries &series) {
    if (!series.roundRecorded || series.finished) {
        return false;
    }
    // Для индексов 0 и 1 выражение 1 - index выбирает второго участника.
    series.xPlayer = 1 - series.xPlayer;
    series.roundRecorded = false;
    return true;
}

int seriesWinner(const MatchSeries &series) {
    if (!series.finished) {
        return -1;
    }
    if (series.wins[0] >= series.target) {
        return 0;
    }
    return 1;
}
