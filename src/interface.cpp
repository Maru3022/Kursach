#include "interface.h"
#include "ui.h"

void Application::resetRound() {
    resetGame(game);
    resultRecorded = false;
    lastMoveTime = GetTime();
}

void Application::beginMatch(int index) {
    if (!startBracketMatch(championship, index)) {
        return;
    }
    matchIndex = index;
    mode = Mode::Tournament;
    resetRound();
    screen = Screen::Game;
    saveChampionship((saveDirectory / "tournament.txt").string(), championship);
}

void Application::drawScreen() {
    switch (screen) {
    case Screen::Menu:
        drawMenu();
        break;
    case Screen::QuickSetup:
    case Screen::SeriesSetup:
        drawDuelSetup();
        break;
    case Screen::TournamentSetup:
        drawTournamentSetup();
        break;
    case Screen::Bracket:
        drawBracket();
        break;
    case Screen::Game:
        drawGame();
        break;
    case Screen::Stats:
        drawStatistics();
        break;
    case Screen::Rules:
        drawRules();
        break;
    }
}

void Application::drawExitConfirmation() {
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{0, 0, 0, 170});
    Rectangle box = {390, 270, 500, 230};
    DrawRectangleRounded(box, .08f, 8, PANEL);
    centered("Турнир сохранён. Выйти в меню?", {410, 300, 460, 60}, 22);
    if (button("Выйти", {430, 410, 190, 50})) {
        screen = Screen::Menu;
        confirmExit = false;
    }
    if (button("Остаться", {660, 410, 190, 50})) {
        confirmExit = false;
    }
}

int Application::run() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 800, "Крестики-нолики");
    SetWindowMinSize(1280, 800);
    // Небольшой отступ от края экрана при масштабировании Windows.
    SetWindowPosition(30, 30);
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);
    int codepoints[400];
    int count = 0;
    for (int i = 32; i <= 126; i++) {
        codepoints[count++] = i;
    }
    for (int i = 0x400; i <= 0x4ff; i++) {
        codepoints[count++] = i;
    }
    codepoints[count++] = 0x2014;
    codepoints[count++] = 0x2026;
    std::string fontPath = std::string(GetApplicationDirectory()) + "assets/fonts/DejaVuSans.ttf";
    Font uiFont = LoadFontEx(fontPath.c_str(), 48, codepoints, count);
    if (uiFont.texture.id == 0) {
        CloseWindow();
        return 2;
    }
    SetTextureFilter(uiFont.texture, TEXTURE_FILTER_BILINEAR);
    setUiFont(uiFont);

    saveDirectory = dataDir();
    loadStatistics((saveDirectory / "statistics.txt").string(), statistics);
    hasSave = loadChampionship((saveDirectory / "tournament.txt").string(), championship);
    for (int i = 0; i < 8; i++) {
        setupPlayers[i] = {"Игрок " + std::to_string(i + 1), PlayerType::Human};
    }
    resetRound();
    while (running && !WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BG);
        label("КРЕСТИКИ-НОЛИКИ", 42, 24, 30);
        label("C++17 · raylib · локальные алгоритмы", 44, 61, 16, MUTED);
        drawScreen();
        if (confirmExit) {
            drawExitConfirmation();
        }
        if (!toast.empty()) {
            label(toast, 900, 755, 15, MUTED);
        }
        EndDrawing();
    }
    UnloadFont(uiFont);
    CloseWindow();
    return 0;
}
