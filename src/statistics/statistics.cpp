#include "statistics.h"
#include <fstream>
#include <cstdio>

using namespace std;
bool loadStatistics(const string &path, Statistics &statistics) {
    statistics = Statistics{};
    Statistics loaded;
    ifstream in(path);
    string signature, extra;
    if (!(in >> signature >> loaded.games >> loaded.wins >> loaded.losses >> loaded.draws >>
          loaded.tournaments >> loaded.tournamentWins >> loaded.tournamentLosses) ||
        signature != "TTT1" || (in >> extra)) {
        return false;
    }
    if (loaded.games < 0 || loaded.wins < 0 || loaded.losses < 0 || loaded.draws < 0 ||
        loaded.tournaments < 0 || loaded.tournamentWins < 0 || loaded.tournamentLosses < 0) {
        return false;
    }
    if (static_cast<long long>(loaded.wins) + loaded.losses + loaded.draws > loaded.games ||
        static_cast<long long>(loaded.tournamentWins) + loaded.tournamentLosses >
            loaded.tournaments) {
        return false;
    }
    statistics = loaded;
    return true;
}
bool saveStatistics(const string &path, const Statistics &statistics) {
    ofstream out(path, ios::trunc);
    out << "TTT1\n"
        << statistics.games << ' ' << statistics.wins << ' ' << statistics.losses << ' '
        << statistics.draws << ' ' << statistics.tournaments << ' ' << statistics.tournamentWins
        << ' ' << statistics.tournamentLosses << '\n';
    out.close();
    return bool(out);
}
