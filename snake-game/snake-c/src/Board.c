//
// Created by zincronit on 12/10/26.
//

#include "Board.h"

void init_board(Board* self, int height, int width)
{
    self->width = width;
    self->height = height;
    self->fruit = (Position){0, 0};
}

void spawn_fruit(Board* self, const Snake* snake)
{

    Position candidate;
    do
    {
        candidate = (Position){rand() % self->height, rand() % self->width};
    } while (is_position_occupied(snake, candidate));
    self->fruit = candidate;
}

bool is_out_of_bounds(const Board* self, const Snake* snake)
{
    Position head = get_head_pos(snake);
    bool is_valid_x_pos = head.x >= 0 && head.x < self->height;
    bool is_valid_y_pos = head.y >= 0 && head.y < self->width;
    return !(is_valid_x_pos && is_valid_y_pos);
}
