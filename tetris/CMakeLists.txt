cmake_minimum_required(VERSION 3.16)

project(Tetris)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Tetris
        src/main.cpp
        src/controller/controller.cpp
        src/state/state_machine.cpp
        src/model/field.cpp
        src/model/piece.cpp
        src/model/game.cpp
        src/view/view.cpp
        src/input/input.cpp
        src/mode/classic_mode.cpp
        src/mode/fast_mode.cpp
        src/model/bonus_piece.cpp
        src/model/heavy_piece.cpp
)

target_include_directories(Tetris PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)
