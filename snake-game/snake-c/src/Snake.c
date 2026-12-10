//
// Created by zincronit on 12/9/26.
//

#include "Snake.h"
#define INCREASE 5

static Position get_head_pos(const Snake* self)
{
    Position head_pos;
    head_pos.x = self->body->x;
    head_pos.y = self->body->y;
    return head_pos;
}

static void append_capacity(Snake* self)
{
    size_t capacity = self->capacity + INCREASE;
    Position* aux = realloc(self->body, capacity * sizeof(Position));
    if (aux == NULL) return;
    self->body = aux;
    self->capacity = capacity;
}

static void move_to(Snake* self, Position next_position)
{
    Position curr;
    Position* end = self->body + self->body_size;
    for (Position* current = self->body; current < end; current++)
    {
        curr = *current;
        *current = next_position;
        next_position = curr;
    }
}

bool has_self_collision(const Snake* self)
{
    Position* end = self->body + self->body_size;
    Position head_pos = get_head_pos(self);
    for (Position* current = self->body + 2; current < end; current++)
    {
        if (head_pos.x == current->x && head_pos.y == current->y) return true;
    }
    return false;
}


void increment_long(Snake* self, const Position position)
{
    self->body_size++;
    if (self->body_size >= self->capacity)
        append_capacity(self);
    *(self->body + self->body_size - 1) = position;
}

void move(Snake* self, bool can_grow)
{
    Position tail_pos = *(self->body + self->body_size - 1);
    Position head = get_head_pos(self);
    switch (self->current_direction)
    {
        case DIR_NONE: break;
        case DIR_UP: move_to(self, (Position){head.x - 1, head.y});
            break;
        case DIR_LEFT: move_to(self, (Position){head.x, head.y - 1});
            break;
        case DIR_DOWN: move_to(self, (Position){head.x + 1, head.y});
            break;
        case DIR_RIGHT: move_to(self, (Position){head.x, head.y + 1});
    }
    if (can_grow) increment_long(self, tail_pos);
}
