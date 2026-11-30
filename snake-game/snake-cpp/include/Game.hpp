//
// Created by zincronit on 11/29/26.
//

#ifndef SNAKE_CPP_GAME_HPP
#define SNAKE_CPP_GAME_HPP

#include "Board.hpp"

class Game
{
private:
    Board board;
    Snake snake;
    bool is_game_over;

public:
    explicit Game();
    ~Game() = default;
    void run();
};

#endif //SNAKE_CPP_GAME_HPP
