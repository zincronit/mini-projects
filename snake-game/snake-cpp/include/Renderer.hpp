//
// Created by zincronit on 12/8/26.
//

#ifndef SNAKE_CPP_RENDERER_HPP
#define SNAKE_CPP_RENDERER_HPP

#include "Position.hpp"
#include "Board.hpp"
#include <ncurses.h>

class Renderer
{
public:
    explicit Renderer();

    ~Renderer();

    Renderer(class Renderer&) = delete;

    class Renderer& operator =(class Renderer&) = delete;

    [[nodiscard]]
    InputAction poll_input();

    void render(const class Board&, const class Snake&, int);

    void render_game_over(int);
};


#endif //SNAKE_CPP_RENDERER_HPP
