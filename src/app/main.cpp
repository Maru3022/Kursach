#include "game_controller.h"
#include <QApplication>
#include <QCoreApplication>
#include <QFile>
#include <QMessageBox>
#include <QMainWindow>
#include <QUrl>
#include <QWebChannel>
#include <QWebEngineView>
#include <cstdlib>
#include <ctime>

using namespace std;

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("TicTacToe");
    QApplication::setOrganizationName("Kursach");
    srand(static_cast<unsigned int>(time(nullptr)));

    const QString webFolder = QCoreApplication::applicationDirPath() + "/web";
    const QString pagePath = webFolder + "/index.html";
    if (!QFile::exists(pagePath)) {
        QMessageBox::critical(nullptr, "Ошибка запуска",
            "Не найдена папка web рядом с программой. Переустановите приложение.");
        return 1;
    }

    QMainWindow window;
    window.setWindowTitle("Крестики-нолики");
    window.resize(900, 760);

    auto *view = new QWebEngineView(&window);
    auto *channel = new QWebChannel(view->page());
    auto *game = new GameController(&window);
    channel->registerObject("game", game);
    view->page()->setWebChannel(channel);
    window.setCentralWidget(view);
    view->load(QUrl::fromLocalFile(pagePath));

    window.show();
    return app.exec();
}
