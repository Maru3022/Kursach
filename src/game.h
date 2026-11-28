#pragma once

// ' ' — пустая клетка или незаконченная партия; 'D' — ничья.
struct Game {
    char board[3][3];
    char turn;
    char result;
    int line[3]; // Номера клеток победной линии (0–8), либо -1.
};

char other(char symbol);
void resetGame(Game &game);
char evaluate(const char board[3][3], int *winningLine = nullptr);
bool play(Game &game, int row, int column);
