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

bool has_self_collision(const Snake*);

void increment_long(Snake*, Position);

void move(Snake* , bool );
// bool is_out_of_bounds(const Snake*, const)

#endif //SNAKE_C_SNAKE_H
