cmake_minimum_required(VERSION 3.21)
project(TicTacToe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets WebEngineWidgets WebChannel)

add_executable(TicTacToe
    src/app/main.cpp
    src/app/game_controller.cpp
    src/app/game_controller.h
    src/game/game.cpp
    src/game/game.h
    src/computer/computer.cpp
    src/computer/computer.h
    src/statistics/statistics.cpp
    src/statistics/statistics.h
    src/tournament/series.cpp
    src/tournament/series.h
    src/tournament/tournament.cpp
    src/tournament/tournament.h
    src/tournament/tournament_storage.cpp
)

# Заголовки разложены по тематическим папкам; добавляем их в пути поиска.
target_include_directories(TicTacToe PRIVATE
    src/app
    src/game
    src/computer
    src/statistics
    src/tournament
)

target_link_libraries(TicTacToe PRIVATE
    Qt6::Widgets
    Qt6::WebEngineWidgets
    Qt6::WebChannel
)

# Keep the HTML/CSS/JS files next to the executable in sync on every build.
# A CSS-only change does not relink TicTacToe, so POST_BUILD on the executable
# alone can leave a stale web/ directory in an existing build folder.
add_custom_target(copy_web_assets
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/web"
        "$<TARGET_FILE_DIR:TicTacToe>/web"
    COMMENT "Copying web UI assets next to TicTacToe executable"
)
add_dependencies(TicTacToe copy_web_assets)

install(TARGETS TicTacToe RUNTIME DESTINATION .)
install(DIRECTORY web DESTINATION .)
install(FILES README.txt DESTINATION .)
