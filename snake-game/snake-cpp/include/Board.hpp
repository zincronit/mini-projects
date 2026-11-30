//
// Created by zincronit on 11/29/26.
//

#ifndef SNAKE_CPP_BOARD_HPP
#define SNAKE_CPP_BOARD_HPP

#include <random>
#include "Snake.hpp"

class Board
{
private:
    int height;
    int width;
    struct Position fruit;
    std::mt19937 rng;

public:
    explicit Board(int height = 100, int width = 100);

    ~Board() = default;

    [[nodiscard]]bool is_out_of_range(const class Snake&) const;

    void spaw_fruit(const class Snake&);
};


#endif //SNAKE_CPP_BOARD_HPP
