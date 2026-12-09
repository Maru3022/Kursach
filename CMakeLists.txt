cmake_minimum_required(VERSION 3.21)
project(TicTacToe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets WebEngineWidgets WebChannel)

add_executable(TicTacToe
    src/main.cpp
    src/game_controller.cpp
    src/game_controller.h
    src/game.cpp
    src/computer.cpp
    src/series.cpp
    src/tournament.cpp
    src/tournament_storage.cpp
    src/statistics.cpp
)

target_include_directories(TicTacToe PRIVATE src)
target_link_libraries(TicTacToe PRIVATE
    Qt6::Widgets
    Qt6::WebEngineWidgets
    Qt6::WebChannel
)

add_custom_command(TARGET TicTacToe POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/web"
    "$<TARGET_FILE_DIR:TicTacToe>/web"
)

install(TARGETS TicTacToe RUNTIME DESTINATION .)
install(DIRECTORY web DESTINATION .)
install(FILES README.txt DESTINATION .)
