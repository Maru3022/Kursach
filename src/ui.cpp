#include "ui.h"
#include <cstdlib>

static Font uiFont{};

void setUiFont(Font font) {
    uiFont = font;
}

void label(const std::string &text, float x, float y, float size, Color color) {
    DrawTextEx(uiFont, text.c_str(), {x, y}, size, 1, color);
}

void centered(const std::string &text, Rectangle bounds, float size, Color color) {
    while (size > 11 && MeasureTextEx(uiFont, text.c_str(), size, 1).x > bounds.width - 18) {
        size -= 1;
    }
    Vector2 textSize = MeasureTextEx(uiFont, text.c_str(), size, 1);
    label(text, bounds.x + (bounds.width - textSize.x) / 2,
          bounds.y + (bounds.height - textSize.y) / 2, size, color);
}

bool button(const std::string &text, Rectangle bounds, bool selected, bool enabled) {
    bool hover = enabled && CheckCollisionPointRec(GetMousePosition(), bounds);
    Color fill = PANEL2;
    if (!enabled) {
        fill = Color{39, 49, 65, 255};
    } else if (hover) {
        fill = Color{66, 118, 215, 255};
    } else if (selected) {
        fill = BLUE;
    }
    DrawRectangleRounded(bounds, .18f, 8, fill);
    centered(text, bounds, 20, enabled ? TEXT : Color{105, 116, 132, 255});
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void editText(std::string &value, Rectangle bounds, bool active, const std::string &hint) {
    DrawRectangleRounded(bounds, .13f, 8, active ? PANEL2 : PANEL);
    label(value.empty() ? hint : value, bounds.x + 14, bounds.y + 13, 19,
          value.empty() ? MUTED : TEXT);
    if (!active) {
        return;
    }
    for (int code = GetCharPressed(); code > 0; code = GetCharPressed()) {
        if (code >= 32 && code <= 0x04ff && value.size() < 40) {
            int byteCount = 0;
            const char *character = CodepointToUTF8(code, &byteCount);
            value.append(character, byteCount);
        }
    }
    if (IsKeyPressed(KEY_BACKSPACE) && !value.empty()) {
        // Один русский символ занимает несколько байтов UTF-8. Удаляем его целиком.
        size_t characterStart = value.size() - 1;
        while (characterStart > 0 &&
               (static_cast<unsigned char>(value[characterStart]) & 0xc0) == 0x80) {
            --characterStart;
        }
        value.erase(characterStart);
    }
}

std::filesystem::path dataDir() {
#ifdef _WIN32
    const char *base = std::getenv("LOCALAPPDATA");
#else
    const char *base = std::getenv("XDG_DATA_HOME");
    if (!base) {
        base = std::getenv("HOME");
    }
#endif
    std::filesystem::path directory = GetApplicationDirectory();
    if (base != nullptr) {
        directory = base;
    }
    directory /= "TicTacToe";
    std::error_code error;
    std::filesystem::create_directories(directory, error);
    return directory;
}

int computerDifficulty(PlayerType type) {
    if (type == PlayerType::Hard) {
        return 2;
    }
    if (type == PlayerType::Medium) {
        return 1;
    }
    return 0;
}

std::string typeName(PlayerType type) {
    const char *names[] = {"Человек", "Компьютер: лёгкий", "Компьютер: средний",
                           "Компьютер: сложный"};
    return names[static_cast<int>(type)];
}

void drawMark(char mark, Rectangle cell) {
    if (mark == 'X') {
        DrawLineEx({cell.x + 30, cell.y + 30},
                   {cell.x + cell.width - 30, cell.y + cell.height - 30}, 8, BLUE);
        DrawLineEx({cell.x + cell.width - 30, cell.y + 30},
                   {cell.x + 30, cell.y + cell.height - 30}, 8, BLUE);
    } else if (mark == 'O') {
        DrawRing({cell.x + cell.width / 2, cell.y + cell.height / 2}, cell.width * .27f,
                 cell.width * .33f, 0, 360, 64, ORANGE);
    }
}

void drawBoard(Game &game, bool inputAllowed, Rectangle area) {
    float gap = 10, side = (area.width - gap * 2) / 3;
    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 3; column++) {
            Rectangle cell = {area.x + column * (side + gap), area.y + row * (side + gap), side,
                              side};
            bool win = false;
            for (int winningCell : game.line) {
                if (winningCell == row * 3 + column) {
                    win = true;
                }
            }
            bool hover = inputAllowed && game.board[row][column] == ' ' &&
                         CheckCollisionPointRec(GetMousePosition(), cell);
            Color fill = PANEL;
            if (win) {
                fill = Color{35, 91, 83, 255};
            } else if (hover) {
                fill = Color{42, 63, 94, 255};
            }
            DrawRectangleRounded(cell, .12f, 8, fill);
            if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                play(game, row, column);
            }
            drawMark(game.board[row][column], cell);
        }
    }
}

std::string participantName(const Championship &championship, int i) {
    return i < 0 ? "Ожидание победителя" : championship.players[i].name;
}

Rectangle cardRect(int i) {
    if (i < 4) {
        return {45.0f, 145.0f + i * 142, 300, 104};
    }
    if (i < 6) {
        return {490.0f, 216.0f + (i - 4) * 284, 300, 104};
    }
    return {935, 358, 300, 104};
}

void drawConnections() {
    for (int i = 0; i < 4; i++) {
        Rectangle a = cardRect(i), b = cardRect(4 + i / 2);
        float y = a.y + a.height / 2, by = b.y + b.height / 2;
        DrawLineEx({a.x + a.width, y}, {410, y}, 2, PANEL2);
        DrawLineEx({410, y}, {410, by}, 2, PANEL2);
        DrawLineEx({410, by}, {b.x, by}, 2, PANEL2);
    }
    for (int i = 4; i < 6; i++) {
        Rectangle a = cardRect(i), b = cardRect(6);
        float y = a.y + a.height / 2, by = b.y + b.height / 2;
        DrawLineEx({a.x + a.width, y}, {860, y}, 2, PANEL2);
        DrawLineEx({860, y}, {860, by}, 2, PANEL2);
        DrawLineEx({860, by}, {b.x, by}, 2, PANEL2);
    }
}

bool drawMatchCard(const Championship &championship, int i) {
    const BracketMatch &match = championship.matches[i];
    Rectangle bounds = cardRect(i);
    bool current = championship.currentMatch == i;
    Color fill = PANEL;
    if (match.completed) {
        fill = Color{27, 69, 61, 255};
    } else if (current) {
        fill = Color{29, 65, 119, 255};
    }
    bool hover =
        match.available && !match.completed && CheckCollisionPointRec(GetMousePosition(), bounds);
    if (hover) {
        fill = PANEL2;
    }
    DrawRectangleRounded(bounds, .10f, 8, fill);
    if (current) {
        DrawRectangleRoundedLinesEx(bounds, .10f, 8, 2, BLUE);
    } else if (match.completed) {
        DrawRectangleRoundedLinesEx(bounds, .10f, 8, 2, GREEN);
    }
    Color a = match.completed && match.winner != match.player[0] ? MUTED : TEXT,
          b = match.completed && match.winner != match.player[1] ? MUTED : TEXT;
    label(participantName(championship, match.player[0]), bounds.x + 13, bounds.y + 12, 17, a);
    label(std::to_string(match.series.wins[0]), bounds.x + bounds.width - 30, bounds.y + 12, 18, a);
    label(participantName(championship, match.player[1]), bounds.x + 13, bounds.y + 43, 17, b);
    label(std::to_string(match.series.wins[1]), bounds.x + bounds.width - 30, bounds.y + 43, 18, b);
    std::string status = "Ожидание";
    Color statusColor = MUTED;
    if (match.completed) {
        status = "Завершён";
        statusColor = GREEN;
    } else if (current) {
        status = "Идёт матч";
        statusColor = BLUE;
    } else if (match.available) {
        status = "Готов к игре";
    }
    label(status, bounds.x + 13, bounds.y + 76, 13, statusColor);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
