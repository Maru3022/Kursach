#pragma once

// Координаты выбранного компьютером хода. Значение {-1, -1} означает,
// что свободного/допустимого хода нет.
struct Move {
    int row = -1;
    int column = -1;
};

// Числовые значения уровней должны совпадать со значениями,
// которые интерфейс передаёт контроллеру: 0 — легко, 1 — средне, 2 — сложно.
enum class Difficulty { Easy = 0, Medium = 1, Hard = 2 };

// Лёгкий уровень: случайная свободная клетка.
Move getRandomMove(char board[3][3]);

// Средний уровень: тактические правила (победа, блокировка, вилки, центр и углы).
Move getMediumMove(char board[3][3], char computer, char human);

// Minimax: оценивает позицию с точки зрения компьютера.
// depth учитывает глубину победы/поражения, maximizing определяет чей ход перебирается.
int minimax(char board[3][3], int depth, bool maximizing, char computer, char human);

// Сложный уровень: перебирает возможные ходы и выбирает ход с лучшей оценкой.
Move getBestMove(char board[3][3], char computer, char human);

// Общая точка входа для выбора уровня сложности. difficulty — числовое значение 0..2.
Move getComputerMove(char board[3][3], int difficulty, char computer, char human);
