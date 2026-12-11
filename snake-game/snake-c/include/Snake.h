//
// Created by zincronit on 12/9/26.
//

#ifndef SNAKE_C_SNAKE_H
#define SNAKE_C_SNAKE_H


#include "Position.h"
#include <stdlib.h>

typedef struct
{
    Position* body;
    size_t body_size;
    size_t capacity;
    Direction current_direction;
} Snake;

Position get_head_pos(const Snake*);

void snake_constructor(Snake*, Position);

void snake_destructor(Snake*);

bool has_self_collision(const Snake*);

void snake_move(Snake*, bool);

bool is_position_occupied(const Snake*, Position);

Position get_next_head_pos(const Snake*);

#endif //SNAKE_C_SNAKE_H
