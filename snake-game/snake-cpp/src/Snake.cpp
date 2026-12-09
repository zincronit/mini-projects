//
// Created by zincronit on 11/28/26.
//

#include "Snake.hpp"
//

Snake::Snake(struct Position initial_position)
{
    using enum Direction;
    body.push_front(initial_position);
    body.push_back({initial_position.x, initial_position.y - 1});
    body.push_back({initial_position.x, initial_position.y - 2});
    current_direction = NONE;
}

void Snake::increment_long(struct Position tail_position)
{
    body.push_back(tail_position);
}

bool Snake::has_self_collision() const
{
    const struct Position head_position = body.front();
    // siempre dara "false" debido a que siempre incluye a body.front();
    // for (const auto current: body)
    //     if (current == head_position) return false;
    const std::size_t size = body.size();
    for (std::size_t i = 1; i < size; ++i)
        if (body[i] == head_position) return true;
    return false;
}

struct Position Snake::get_head_pos() const
{
    return {body.front().x, body.front().y};
}

bool Snake::is_position_occupied(struct Position pos) const
{
    const std::size_t size = body.size();
    for (std::size_t i = 0; i < size; ++i)
        if (body[i] == pos) return true;
    return false;
}

void Snake::move(bool can_grow)
{
    using enum Direction;
    auto moving = [&](struct Position next_pos)-> void
    {
        struct Position current_pos{};
        const std::size_t size = body.size();
        for (std::size_t i = 0; i < size; ++i)
        {
            current_pos = body[i];
            body[i] = next_pos;
            next_pos = current_pos;
        }
    };
    struct Position tail_position = body.back();
    switch (current_direction)
    {
        case NONE: break;
        case UP: moving({body.front().x - 1, body.front().y});
            break;
        case LEFT: moving({body.front().x, body.front().y - 1});
            break;
        case DOWN: moving({body.front().x + 1, body.front().y});
            break;
        case RIGHT: moving({body.front().x, body.front().y + 1});
            break;
        default: break;
    }
    if (can_grow) increment_long(tail_position);
}

Direction Snake::get_current_direction() const { return current_direction; }

std::vector<struct Position> Snake::get_body() const
{
    std::vector<struct Position> body;
    for (int i = 1; i < this->body.size(); i++)
        body.push_back(this->body[i]);
    return body;
}

void Snake::set_current_direction(Direction new_direction)
{
    current_direction = new_direction;
}

struct Position Snake::get_next_head_pos() const
{
    using enum Direction;
    struct Position head = body.front();
    switch (current_direction)
    {
        case UP: return {head.x - 1, head.y};
        case LEFT: return {head.x, head.y - 1};
        case DOWN: return {head.x + 1, head.y};
        case RIGHT: return {head.x, head.y + 1};
        default: return {-1, -1};
    }
}
