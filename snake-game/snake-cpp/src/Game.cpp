//
// Created by zincronit on 11/29/26.
//

#include "Game.hpp"

Game::Game() : board(), snake({10, 10}), is_game_over(false) {}

void Game::run()
{
    // falta agregar la logica del juego
    // por ahora vamos bien jaja
    while (not is_game_over())
    {
        snake.move()
    }
}
