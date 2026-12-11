//
// Created by zincronit on 12/10/26.
//

#ifndef SNAKE_C_RENDERER_H
#define SNAKE_C_RENDERER_H

#include "ncurses.h"
#include "Board.h"

void init_renderer();

InputAction poll_input();

void render(const Board*, const Snake*, int);

void game_over(int);

#endif //SNAKE_C_RENDERER_H
