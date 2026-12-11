#include "tournament.h"
#include <fstream>
#include <iomanip>

using namespace std;

bool saveChampionship(const string &path, const Championship &championship) {
    ofstream out(path, ios::trunc);
    if (!out) {
        return false;
    }
    out << "TTTCH2 " << championship.target << ' ' << championship.currentMatch << ' '
        << championship.champion << ' ' << championship.started << '\n';
    for (const Participant &participant : championship.players) {
        out << static_cast<int>(participant.type) << ' ' << quoted(participant.name) << '\n';
    }
    for (const BracketMatch &match : championship.matches) {
        out << match.player[0] << ' ' << match.player[1] << ' ' << match.available << ' '
            << match.completed << ' ' << match.winner << ' ' << match.series.target << ' '
            << match.series.wins[0] << ' ' << match.series.wins[1] << ' ' << match.series.draws
            << ' ' << match.series.games << ' ' << match.series.xPlayer << ' '
            << match.series.roundRecorded << ' ' << match.series.finished << '\n';
    }
    return bool(out);
}

bool loadChampionship(const string &path, Championship &championship) {
    ifstream in(path);
    string signature;
    Championship loaded;
    if (!(in >> signature >> loaded.target >> loaded.currentMatch >> loaded.champion >>
          loaded.started) ||
        signature != "TTTCH2") {
        return false;
    }
    for (Participant &participant : loaded.players) {
        int type;
        if (!(in >> type >> quoted(participant.name)) || type < 0 || type > 3) {
            return false;
        }
        participant.type = static_cast<PlayerType>(type);
    }
    for (BracketMatch &match : loaded.matches) {
        if (!(in >> match.player[0] >> match.player[1] >> match.available >> match.completed >>
              match.winner >> match.series.target >> match.series.wins[0] >> match.series.wins[1] >>
              match.series.draws >> match.series.games >> match.series.xPlayer >>
              match.series.roundRecorded >> match.series.finished)) {
            return false;
        }
    }
    if ((loaded.target != 1 && loaded.target != 3 && loaded.target != 5 && loaded.target != 7) ||
        loaded.currentMatch < -1 || loaded.currentMatch > 6 || loaded.champion < -1 ||
        loaded.champion > 7) {
        return false;
    }
    for (const auto &match : loaded.matches) {
        if (match.player[0] < -1 || match.player[0] > 7 || match.player[1] < -1 ||
            match.player[1] > 7 || match.winner < -1 || match.winner > 7 ||
            match.series.target != loaded.target || match.series.wins[0] < 0 ||
            match.series.wins[1] < 0 || match.series.draws < 0) {
            return false;
        }
    }
    // Только после успешного чтения заменяем текущее состояние.
    championship = loaded;
    return true;
}
