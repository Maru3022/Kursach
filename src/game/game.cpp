#include "game.h"

using namespace std;

char other(char symbol) {
    if (symbol == 'X') {
        return 'O';
    }
    return 'X';
}

void resetGame(Game &game) {
    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 3; column++) {
            game.board[row][column] = ' ';
        }
    }
    game.turn = 'X';
    game.result = ' ';
    for (int index = 0; index < 3; index++) {
        game.line[index] = -1;
    }
}

char evaluate(const char board[3][3], int *winningLine) {
    // Три строки, три столбца и две диагонали. Номер клетки = row * 3 + column.
    const int lines[8][3] = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6},
                             {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};
    for (int index = 0; index < 8; index++) {
        int first = lines[index][0];
        int second = lines[index][1];
        int third = lines[index][2];
        char symbol = board[first / 3][first % 3];
        if (symbol == ' ') {
            continue;
        }
        if (symbol == board[second / 3][second % 3] && symbol == board[third / 3][third % 3]) {
            if (winningLine != nullptr) {
                for (int cell = 0; cell < 3; cell++) {
                    winningLine[cell] = lines[index][cell];
                }
            }
            return symbol;
        }
    }
    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 3; column++) {
            if (board[row][column] == ' ') {
                return ' ';
            }
        }
    }
    return 'D';
}

bool play(Game &game, int row, int column) {
    if (game.result != ' ') {
        return false;
    }
    if (row < 0 || row >= 3 || column < 0 || column >= 3) {
        return false;
    }
    if (game.board[row][column] != ' ') {
        return false;
    }
    game.board[row][column] = game.turn;
    game.result = evaluate(game.board, game.line);
    if (game.result == ' ') {
        game.turn = other(game.turn);
    }
    return true;
}
