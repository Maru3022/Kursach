#include "interface.h"
#include "ui.h"

void Application::drawMenu() {
    label("Три в ряд. Один победитель.", 390, 135, 30);
    const char *items[] = {"Быстрая игра", "Серия матчей", "Турнирная сетка",
                           "Статистика",   "Правила",      "Выход"};
    for (int i = 0; i < 6; i++) {
        if (button(items[i], {420.0f, 205.0f + i * 78, 440, 58})) {
            if (i == 0) {
                screen = Screen::QuickSetup;
            }
            if (i == 1) {
                screen = Screen::SeriesSetup;
            }
            if (i == 2) {
                screen = hasSave ? Screen::Bracket : Screen::TournamentSetup;
            }
            if (i == 3) {
                screen = Screen::Stats;
            }
            if (i == 4) {
                screen = Screen::Rules;
            }
            if (i == 5) {
                running = false;
            }
        }
    }
}

void Application::drawDuelSetup() {
    bool isSeries = screen == Screen::SeriesSetup;
    label(isSeries ? "СЕРИЯ МАТЧЕЙ" : "БЫСТРАЯ ИГРА", 55, 115, 28);
    for (int playerIndex = 0; playerIndex < 2; playerIndex++) {
        label("Участник " + std::to_string(playerIndex + 1), 80 + playerIndex * 590, 175, 18,
              MUTED);
        Rectangle inputBounds = {80.0f + playerIndex * 590, 208, 530, 50};
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(GetMousePosition(), inputBounds)) {
            activeInput = playerIndex;
        }
        editText(duel[playerIndex].name, inputBounds, activeInput == playerIndex, "Введите имя");
        for (int typeIndex = 0; typeIndex < 4; typeIndex++) {
            if (button(typeName(static_cast<PlayerType>(typeIndex)),
                       {80.0f + playerIndex * 590, 280.0f + typeIndex * 58, 530, 45},
                       duel[playerIndex].type == static_cast<PlayerType>(typeIndex))) {
                duel[playerIndex].type = static_cast<PlayerType>(typeIndex);
                if (typeIndex != 0) {
                    duel[playerIndex].name = typeName(duel[playerIndex].type);
                }
            }
        }
    }
    if (!isSeries) {
        label("Кто играет за X", 80, 535, 18, MUTED);
        if (button("Участник 1", {80, 568, 250, 48}, quickXPlayer == 0)) {
            quickXPlayer = 0;
        }
        if (button("Участник 2", {350, 568, 250, 48}, quickXPlayer == 1)) {
            quickXPlayer = 1;
        }
    } else {
        label("До скольких побед", 80, 535, 18, MUTED);
        int targets[] = {3, 5, 7};
        for (int i = 0; i < 3; i++) {
            if (button(std::to_string(targets[i]), {80.0f + i * 175, 568, 155, 48},
                       target == targets[i])) {
                target = targets[i];
            }
        }
    }
    if (button("Назад", {80, 680, 250, 55})) {
        screen = Screen::Menu;
    }
    if (button("Начать", {950, 680, 250, 55})) {
        if (duel[0].name.empty()) {
            duel[0].name = "Игрок 1";
        }
        if (duel[1].name.empty()) {
            duel[1].name = "Игрок 2";
        }
        mode = isSeries ? Mode::Series : Mode::Quick;
        if (isSeries) {
            resetSeries(series, target);
        }
        resetRound();
        screen = Screen::Game;
    }
}

void Application::drawTournamentSetup() {
    label("СОЗДАНИЕ ТУРНИРА", 42, 104, 27);
    label("Нажмите тип, чтобы переключить уровень компьютерного соперника", 42, 142, 17, MUTED);
    for (int i = 0; i < 8; i++) {
        float x = i < 4 ? 55 : 660, y = 190 + (i % 4) * 100;
        Rectangle inputBounds = {x, y, 390, 42};
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(GetMousePosition(), inputBounds)) {
            activeInput = i;
        }
        editText(setupPlayers[i].name, inputBounds, activeInput == i, "Имя участника");
        if (button(typeName(setupPlayers[i].type), {x + 410, y, 150, 42})) {
            int typeIndex = (static_cast<int>(setupPlayers[i].type) + 1) % 4;
            setupPlayers[i].type = static_cast<PlayerType>(typeIndex);
            if (typeIndex != 0) {
                setupPlayers[i].name = typeName(setupPlayers[i].type) + " " + std::to_string(i + 1);
            }
        }
    }
    label("Побед в противостоянии:", 55, 615, 18, MUTED);
    int targets[] = {1, 3, 5};
    for (int i = 0; i < 3; i++) {
        if (button(std::to_string(targets[i]), {300.0f + i * 90, 600, 75, 45},
                   target == targets[i])) {
            target = targets[i];
        }
    }
    if (button("Главное меню", {55, 690, 260, 52})) {
        screen = Screen::Menu;
    }
    if (button("Создать турнир", {930, 690, 295, 52})) {
        for (int i = 0; i < 8; i++) {
            if (setupPlayers[i].name.empty()) {
                setupPlayers[i].name = "Игрок " + std::to_string(i + 1);
            }
        }
        createChampionship(championship, setupPlayers, target);
        hasSave = true;
        saveChampionship((saveDirectory / "tournament.txt").string(), championship);
        screen = Screen::Bracket;
    }
}

void Application::drawStatistics() {
    label("СТАТИСТИКА", 55, 120, 28);
    std::string rows[] = {"Всего быстрых партий: " + std::to_string(statistics.games),
                          "Побед участника 1: " + std::to_string(statistics.wins),
                          "Поражений участника 1: " + std::to_string(statistics.losses),
                          "Ничьих: " + std::to_string(statistics.draws),
                          "Завершено турниров: " + std::to_string(statistics.tournaments)};
    for (int i = 0; i < 5; i++) {
        DrawRectangleRounded({55, 175.0f + i * 72, 650, 54}, .12f, 8, PANEL);
        label(rows[i], 80, 190.0f + i * 72, 20);
    }
    if (button("Сбросить", {55, 560, 250, 52})) {
        statistics = Statistics{};
        saveStatistics((saveDirectory / "statistics.txt").string(), statistics);
        toast = "Статистика сброшена";
    }
    if (button("В меню", {55, 640, 250, 52})) {
        screen = Screen::Menu;
    }
}

void Application::drawRules() {
    label("ПРАВИЛА И АЛГОРИТМЫ", 55, 115, 28);
    const char *rules[] = {
        "X всегда ходит первым. Побеждают три одинаковых символа в ряд.",
        "Лёгкий компьютер выбирает случайную свободную клетку.",
        "Средний проверяет победу, защиту, вилки, затем центр, углы и стороны.",
        "Сложный использует оптимальный Minimax и при корректной игре не проигрывает.",
        "В серии ничьи учитываются отдельно, а X меняется после каждой партии.",
        "В сетке победители реально сыгранных серий переходят в следующий раунд."};
    for (int i = 0; i < 6; i++) {
        DrawRectangleRounded({55, 175.0f + i * 70, 1165, 52}, .08f, 8, PANEL);
        label(rules[i], 75, 190.0f + i * 70, 18);
    }
    if (button("В меню", {55, 650, 250, 52})) {
        screen = Screen::Menu;
    }
}
