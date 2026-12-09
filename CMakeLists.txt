cmake_minimum_required(VERSION 3.21)
project(TicTacToe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.5 REQUIRED COMPONENTS Quick Qml QuickControls2)
qt_standard_project_setup(REQUIRES 6.5)

add_library(game_logic
    src/game.cpp
    src/computer.cpp
    src/series.cpp
    src/tournament.cpp
    src/tournament_storage.cpp
    src/statistics.cpp
)
target_include_directories(game_logic PUBLIC src)

# Проверки игровой логики собираются отдельно и не требуют запуска окна.
include(CTest)
if(BUILD_TESTING)
    add_executable(game_tests tests/game_tests.cpp)
    target_link_libraries(game_tests PRIVATE game_logic)
    add_test(NAME game_logic_tests COMMAND game_tests)
endif()

qt_add_executable(TicTacToe
    src/main.cpp
    src/game_controller.h
    src/game_controller.cpp
)

target_link_libraries(TicTacToe PRIVATE
    game_logic
    Qt6::Quick
    Qt6::Qml
    Qt6::QuickControls2
)

qt_add_qml_module(TicTacToe
    URI TicTacToe
    VERSION 1.0
    QML_FILES qml/Main.qml
)

include(GNUInstallDirs)
install(TARGETS TicTacToe
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
