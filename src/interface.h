#pragma once
#include "game.h"
#include "statistics.h"
#include "tournament.h"
#include <filesystem>
#include <string>

enum class Screen { Menu, QuickSetup, SeriesSetup, TournamentSetup, Game, Bracket, Stats, Rules };
enum class Mode { Quick, Series, Tournament };

// Общее состояние окна. Каждый экран имеет свой метод, как в обычном Java-классе.
class Application {
  public:
    int run();

  private:
    std::filesystem::path saveDirectory;
    Statistics statistics;
    Championship championship;
    bool hasSave = false;
    std::array<Participant, 8> setupPlayers;
    Screen screen = Screen::Menu;
    Mode mode = Mode::Quick;
    Game game;
    MatchSeries series;
    Participant duel[2] = {{"Игрок 1", PlayerType::Human},
                           {"Компьютер: сложный", PlayerType::Hard}};
    int quickXPlayer = 0;
    int target = 3;
    int activeInput = -1;
    int matchIndex = -1;
    bool resultRecorded = false;
    bool confirmExit = false;
    bool running = true;
    double lastMoveTime = 0;
    std::string toast;

    void resetRound();
    void beginMatch(int matchIndex);
    void drawScreen();
    void drawExitConfirmation();
    void drawMenu();
    void drawDuelSetup();
    void drawTournamentSetup();
    void drawBracket();
    void drawGame();
    void recordRoundResult(int xPlayer);
    void drawStatistics();
    void drawRules();
};
