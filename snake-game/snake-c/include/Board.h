//
// Created by zincronit on 12/10/26.
//

#ifndef SNAKE_C_BOARD_H
#define SNAKE_C_BOARD_H


#include "Snake.h"
#include <time.h>

typedef struct
{
    int height;
    int width;
    Position fruit;
} Board;

void init_board(Board*, int, int);

void spawn_fruit(Board*,const Snake* );

bool is_out_of_bounds(const Board*, const Snake*);

#endif //SNAKE_C_BOARD_H
