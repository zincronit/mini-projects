//
// Created by zincronit on 12/9/26.
//

#include "Position.h"

bool has_same_position(const Position* self, const Position* other)
{
    return self->x == other->x && self->y == other->y;
}

Position append_position(const Position* self, const Position* other)
{
    // Position* result = malloc(sizeof(Position));
    Position result;
    result.x = self->x + other->x;
    result.y = self->y + other->y;
    return result;
}
