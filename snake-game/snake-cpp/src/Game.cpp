//
// Created by zincronit on 11/29/26.
//

#include "Game.hpp"
#include <chrono>
#include <thread>

Game::Game(int height, int width)
    : board(height, width),
      snake({height / 2, width / 2}),
      is_game_over(false),
      is_running(true),
      score(0)
{
    board.spawn_fruit(snake);
}

void Game::run()
{
    constexpr std::chrono::milliseconds tick_rate(120);

    while (not is_game_over and is_running)
    {
        const auto frame_start = std::chrono::steady_clock::now();

        handle_input();
        update();
        if (is_running and not is_game_over)
            renderer.render(board, snake, score);

        const auto elapsed = std::chrono::steady_clock::now() - frame_start;
        if (elapsed < tick_rate)
            std::this_thread::sleep_for(tick_rate - elapsed);
    }
    if (is_game_over) renderer.render_game_over(score);
}

void Game::update()
{
    if (not is_running or snake.get_current_direction() == Direction::NONE)
        return;
    const Position next_head_position = snake.get_next_head_pos();
    const bool will_eat = next_head_position == board.get_fruit();
    snake.move(will_eat);
    if (board.is_out_of_range(snake) or snake.has_self_collision())
    {
        is_game_over = true;
        return;
    }
    if (will_eat)
    {
        score += 10;
        board.spawn_fruit(snake);
    }
}

void Game::handle_input()
{
    InputAction action = renderer.poll_input();
    using enum InputAction;
    Direction dir = snake.get_current_direction();
    switch (action)
    {
        case MOVE_UP:
        {
            if (dir != Direction::DOWN)
                snake.set_current_direction(Direction::UP);
            break;
        }
        case MOVE_LEFT:
        {
            if (dir != Direction::RIGHT)
                snake.set_current_direction(Direction::LEFT);
            break;
        }
        case MOVE_DOWN:
        {
            if (dir != Direction::UP)
                snake.set_current_direction(Direction::DOWN);
            break;
        }
        case MOVE_RIGHT:
        {
            if (dir != Direction::LEFT)
                snake.set_current_direction(Direction::RIGHT);
            break;
        }
        case QUIT: is_running = false;
            break;
        case NONE: break;
    }
}
