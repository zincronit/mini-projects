//
// Created by zincronit on 11/29/26.
//

#include "Board.hpp"

Board::Board(int height, int width) : height(height),
                                      width(width),
                                      fruit({height / 2, width / 2}),
                                      rng(std::random_device{}()) {}

bool Board::is_out_of_range(const class Snake& snake) const
{
    struct Position head_pos = snake.get_head_pos();
    const bool is_valid_x = head_pos.x >= 0 && head_pos.x < this->height;
    const bool is_valid_y = head_pos.y >= 0 && head_pos.y < this->width;
    return not(is_valid_x and is_valid_y);
};

void Board::spawn_fruit(const class Snake& snake)
{
    std::uniform_int_distribution<int> x_pos(0, height - 1);
    std::uniform_int_distribution<int> y_pos(0, width - 1);
    struct Position candidate{0, 0};
    do
    {
        candidate = {x_pos(rng), y_pos(rng)};
    } while (snake.is_position_occupied(candidate));
    fruit = candidate;
}

int Board::get_height() const { return height; }

int Board::get_width() const { return width; }

struct Position Board::get_fruit() const { return fruit; }