#include "tournament.h"

using namespace std;

void createChampionship(Championship &championship, const array<Participant, 8> &players,
                        int target) {
    championship = Championship{};
    championship.players = players;
    MatchSeries settings;
    resetSeries(settings, target);
    championship.target = settings.target;
    championship.started = true;
    for (BracketMatch &match : championship.matches) {
        resetSeries(match.series, championship.target);
    }
    for (int matchIndex = 0; matchIndex < 4; matchIndex++) {
        championship.matches[matchIndex].player[0] = 2 * matchIndex;
        championship.matches[matchIndex].player[1] = 2 * matchIndex + 1;
        championship.matches[matchIndex].available = true;
    }
}

bool startBracketMatch(Championship &championship, int matchIndex) {
    if (!championship.started || matchIndex < 0 || matchIndex >= 7 ||
        !championship.matches[matchIndex].available || championship.matches[matchIndex].completed) {
        return false;
    }
    if (championship.currentMatch != -1 && championship.currentMatch != matchIndex) {
        return false;
    }
    championship.currentMatch = matchIndex;
    return true;
}
// Матчи 0–3 — четвертьфиналы, 4–5 — полуфиналы, 6 — финал.
static void advanceWinner(Championship &championship, int matchIndex, int winner) {
    if (matchIndex < 4) {
        int nextMatchIndex = 4 + matchIndex / 2, slot = matchIndex % 2;
        championship.matches[nextMatchIndex].player[slot] = winner;
        championship.matches[nextMatchIndex].available =
            championship.matches[nextMatchIndex].player[0] >= 0 &&
            championship.matches[nextMatchIndex].player[1] >= 0;
    } else if (matchIndex < 6) {
        int slot = matchIndex - 4;
        championship.matches[6].player[slot] = winner;
        championship.matches[6].available =
            championship.matches[6].player[0] >= 0 && championship.matches[6].player[1] >= 0;
    } else {
        championship.champion = winner;
    }
}

bool recordBracketGame(Championship &championship, int matchIndex, char result) {
    if (matchIndex < 0 || matchIndex >= 7 || championship.currentMatch != matchIndex ||
        championship.matches[matchIndex].completed) {
        return false;
    }
    BracketMatch &match = championship.matches[matchIndex];
    if (!recordGame(match.series, result)) {
        return false;
    }
    if (match.series.finished) {
        match.winner = match.player[seriesWinner(match.series)];
        match.completed = true;
        advanceWinner(championship, matchIndex, match.winner);
        championship.currentMatch = -1;
    }
    return true;
}

bool nextBracketGame(Championship &championship, int matchIndex) {
    return matchIndex >= 0 && matchIndex < 7 && championship.currentMatch == matchIndex &&
           !championship.matches[matchIndex].completed &&
           prepareNextGame(championship.matches[matchIndex].series);
}

int nextAvailableMatch(const Championship &championship) {
    for (int matchIndex = 0; matchIndex < 7; matchIndex++) {
        if (championship.matches[matchIndex].available &&
            !championship.matches[matchIndex].completed) {
            return matchIndex;
        }
    }
    return -1;
}
