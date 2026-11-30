//
// Created by zincronit on 11/28/26.
//

#ifndef SNAKE_CPP_POSITION_HPP
#define SNAKE_CPP_POSITION_HPP

struct Position
{
    int x;
    int y;

    bool operator ==(const struct Position& other) const
    {
        return this->x == other.x and this->y == other.y;
    };

    struct Position operator +=(const struct Position& other) const
    {
        return {this->x + other.x, this->y + other.y};
    }
};

enum class Direction
{
    NONE,
    UP,
    LEFT,
    DOWN,
    RIGHT
};

enum class Input_action
{
    NONE,
    MOVE_UP,
    MOVE_LEFT,
    MOVE_DOWN,
    MOVE_RIGHT,
    QUIT
};


#endif //SNAKE_CPP_POSITION_HPP
