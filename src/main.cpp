#include "game_controller.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <cstdlib>
#include <ctime>

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName("TicTacToe");
    QGuiApplication::setOrganizationName("Kursach");
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    GameController game;
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("game", &game);
    engine.loadFromModule("TicTacToe", "Main");
    if (engine.rootObjects().isEmpty()) return -1;
    return app.exec();
}