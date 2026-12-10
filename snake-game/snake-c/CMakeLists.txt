cmake_minimum_required(VERSION 4.4)
project(snake_c C)

set(CMAKE_C_STANDARD 23)

add_executable(snake_c
        src/main.c
        include/Position.h
        src/Position.c
        include/Snake.h
        src/Snake.c
)

target_include_directories(snake_c PRIVATE include ${CURSES_INCLUDE_DIRS})
