#include "statistics.h"
#include <fstream>
#include <cstdio>
bool loadStatistics(const std::string &path, Statistics &statistics) {
    statistics = Statistics{};
    Statistics loaded;
    std::ifstream in(path);
    std::string signature, extra;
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
bool saveStatistics(const std::string &path, const Statistics &statistics) {
    std::ofstream out(path, std::ios::trunc);
    out << "TTT1\n"
        << statistics.games << ' ' << statistics.wins << ' ' << statistics.losses << ' '
        << statistics.draws << ' ' << statistics.tournaments << ' ' << statistics.tournamentWins
        << ' ' << statistics.tournamentLosses << '\n';
    out.close();
    return bool(out);
}
