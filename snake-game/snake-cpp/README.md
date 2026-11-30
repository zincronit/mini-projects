# Terminal Snake (C++23)

A terminal-based implementation of the classic Snake game written in modern C++23 using `ncurses` for real-time TUI rendering and CMake for build configuration.

## Features

* **Modular Architecture:** Decoupled game logic separating board state (`Board`), snake movement and collision handling (`Snake`), coordinate arithmetic (`Position`), and rendering.
* **Deterministic & Fair Spawning:** Food generation powered by `std::mt19937` and `std::uniform_int_distribution` within valid board boundaries.
* **Non-Blocking Terminal I/O:** Frame-paced game loop driven by `ncurses` without external game engines or heavy dependencies.
* **Strict Compilation:** Built with `-Wall -Wextra` to enforce clean memory and type safety.

## Project Structure

```text
snake-cpp/
├── CMakeLists.txt
├── include/
│   ├── Board.hpp
│   ├── Position.hpp
│   └── Snake.hpp
└── src/
    ├── Board.cpp
    ├── Position.cpp
    ├── Snake.cpp
    └── main.cpp
