cmake_minimum_required(VERSION 4.4)
project(snake_cpp)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Curses REQUIRED)

add_executable(snake_cpp
        src/main.cpp
        include/Position.hpp
        include/Snake.hpp
        src/Snake.cpp
        src/Board.cpp
        include/Board.hpp
        include/Game.hpp
        src/Game.cpp
        include/Renderer.hpp
        src/Renderer.cpp)

target_include_directories(snake_cpp PRIVATE include ${CURSES_INCLUDE_DIRS})
target_link_libraries(snake_cpp PRIVATE ${CURSES_LIBRARIES})