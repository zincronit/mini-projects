//
// Created by zincronit on 12/9/26.
//

#include "Snake.h"
#define INCREASE 5

Position get_head_pos(const Snake* self)
{
    return (Position){self->body->x, self->body->y};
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

static void increment_long(Snake* self, const Position position)
{
    if (self->body_size >= self->capacity)
        append_capacity(self);
    *(self->body + self->body_size) = position;
    self->body_size++;
}

void snake_constructor(Snake* self, Position initial_pos)
{
    self->capacity = 0;
    self->body_size = 3;
    self->body = nullptr;
    append_capacity(self);
    *(self->body) = (Position){initial_pos.x, initial_pos.y};
    *(self->body + 1) = (Position){initial_pos.x, initial_pos.y - 1};
    *(self->body + 2) = (Position){initial_pos.x, initial_pos.y - 2};
    self->current_direction = DIR_NONE;
}

void snake_destructor(Snake* self)
{
    free(self->body);
    self->body = NULL;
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


void snake_move(Snake* self, bool can_grow)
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

bool is_position_occupied(const Snake* self, Position pos)
{
    Position* end = self->body + self->body_size;
    for (Position* current = self->body; current < end; current++)
    {
        if (has_same_position(*current, pos)) return true;
    }
    return false;
}

Position get_next_head_pos(const Snake* snake)
{
    Position head_pos = get_head_pos(snake);
    switch (snake->current_direction)
    {
        case DIR_UP: return (Position){head_pos.x - 1, head_pos.y};
        case DIR_LEFT: return (Position){head_pos.x, head_pos.y - 1};
        case DIR_DOWN: return (Position){head_pos.x + 1, head_pos.y};
        case DIR_RIGHT: return (Position){head_pos.x, head_pos.y + 1};
        default: return (Position){-1, -1};
    }
}
