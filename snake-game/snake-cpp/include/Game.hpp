//
// Created by zincronit on 11/29/26.
//

#ifndef SNAKE_CPP_GAME_HPP
#define SNAKE_CPP_GAME_HPP

#include "Renderer.hpp"
class Game
{
private:
    Board board;
    Snake snake;
    bool is_game_over;
    bool is_running;
    Renderer renderer;
    int score;
public:
    explicit Game(int , int);
    ~Game() = default;
    void run();
    void update();
    void handle_input();

};

#endif //SNAKE_CPP_GAME_HPP
