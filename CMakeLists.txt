cmake_minimum_required(VERSION 3.20)
project(PacMan)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -Wpedantic)
add_executable(PacMan
        src/main.cpp
        src/Board.cpp
        src/Utf8.cpp
        src/Input.cpp
        src/Renderer.cpp
        src/Player.cpp
        src/Game.cpp
)
target_include_directories(PacMan PRIVATE include)