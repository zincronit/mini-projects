//
// Created by zincronit on 11/28/26.
//

#ifndef SNAKE_CPP_SNAKE_HPP
#define SNAKE_CPP_SNAKE_HPP

#include <deque>
#include "Position.hpp"

class Snake
{
private:
    std::deque<struct Position> body;
    Direction current_direction;

public:

    explicit Snake(struct Position);

    ~Snake() = default;

    void increment_long(struct Position);

    [[nodiscard]] bool has_self_collision() const;

    [[nodiscard]] struct Position get_head_pos() const;

    [[nodiscard]] bool is_position_occupied(struct Position) const;

    void move(enum Direction);

    [[nodiscard]] Direction get_current_direction() const;

};

#endif //SNAKE_CPP_SNAKE_HPP
