cmake_minimum_required(VERSION 4.4)
project(snake_c C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(Curses REQUIRED)

add_executable(snake_c
        src/main.c
        include/Position.h
        include/Snake.h
        src/Snake.c
        include/Board.h
        src/Board.c
        include/Renderer.h
        src/Renderer.c
        include/Game.h
        src/Game.c
)

target_include_directories(snake_c PRIVATE include ${CURSES_INCLUDE_DIRS})
target_link_libraries(snake_c PRIVATE ${CURSES_LIBRARIES})
