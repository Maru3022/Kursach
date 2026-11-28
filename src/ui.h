#pragma once
#include "game.h"
#include "tournament.h"
#include "raylib.h"
#include <filesystem>
#include <string>

// Убираем стандартные макросы цветов raylib, чтобы задать свою палитру.
#undef BLUE
#undef GREEN
#undef ORANGE
#undef RED
#undef TEXT

inline constexpr Color BG = {16, 24, 39, 255}, PANEL = {27, 41, 64, 255},
                       PANEL2 = {35, 52, 78, 255};
inline constexpr Color BLUE = {79, 140, 255, 255}, TEAL = {37, 214, 197, 255},
                       ORANGE = {255, 173, 102, 255};
inline constexpr Color GREEN = {53, 212, 154, 255}, TEXT = {245, 247, 252, 255},
                       MUTED = {170, 184, 204, 255}, RED = {242, 105, 112, 255};
void setUiFont(Font font);

void label(const std::string &text, float x, float y, float size = 22, Color color = TEXT);
void centered(const std::string &text, Rectangle bounds, float size = 22, Color color = TEXT);
bool button(const std::string &text, Rectangle bounds, bool selected = false, bool enabled = true);
void editText(std::string &value, Rectangle bounds, bool active, const std::string &hint);
std::filesystem::path dataDir();
int computerDifficulty(PlayerType type);
std::string typeName(PlayerType type);
void drawMark(char mark, Rectangle cell);
void drawBoard(Game &game, bool inputAllowed, Rectangle area);
std::string participantName(const Championship &championship, int i);
Rectangle cardRect(int i);
void drawConnections();
bool drawMatchCard(const Championship &championship, int i);
