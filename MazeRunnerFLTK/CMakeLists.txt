cmake_minimum_required(VERSION 3.16)
project(MazeRunnerFLTKGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(TERMINAL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../MazeRunner Terminal")

find_package(FLTK CONFIG REQUIRED)

add_executable(MazeRunnerFLTKGame
    main_game_fltk.cpp
    "${TERMINAL_DIR}/Game.cpp"
    "${TERMINAL_DIR}/Maze.cpp"
    "${TERMINAL_DIR}/Player.cpp"
    "${TERMINAL_DIR}/Enemy.cpp"
    "${TERMINAL_DIR}/AI.cpp"
)

target_include_directories(MazeRunnerFLTKGame PRIVATE "${TERMINAL_DIR}")
target_link_libraries(MazeRunnerFLTKGame PRIVATE fltk::fltk)
