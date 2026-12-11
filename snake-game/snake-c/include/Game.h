//
// Created by zincronit on 12/10/26.
//

#ifndef SNAKE_C_GAME_H
#define SNAKE_C_GAME_H

#include "Board.h"
#include "Renderer.h"

typedef struct
{
    Board board;
    Snake snake;
    bool is_game_over;
    bool is_running;
    int score;
} Game;

void game_constructor(Game*, int, int);

void game_destructor(Game*);

void run(Game*);

void update(Game*);

void handle_input(Game* );



#endif //SNAKE_C_GAME_H
