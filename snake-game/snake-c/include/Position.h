//
// Created by zincronit on 12/9/26.
//

#ifndef SNAKE_C_POSITION_H
#define SNAKE_C_POSITION_H

typedef struct
{
    int x;
    int y;
} Position;

static inline bool has_same_position(const Position self, const Position other)
{
    return self.x == other.x && self.y == other.y;
}

typedef enum
{
    DIR_NONE,
    DIR_UP,
    DIR_LEFT,
    DIR_DOWN,
    DIR_RIGHT
} Direction;

typedef enum
{
    NONE,
    MOVE_UP,
    MOVE_LEFT,
    MOVE_DOWN,
    MOVE_RIGHT,
    QUIT
} InputAction;

#endif //SNAKE_C_POSITION_H
