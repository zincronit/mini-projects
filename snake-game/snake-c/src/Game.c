//
// Created by zincronit on 12/10/26.
//

#include "Game.h"
#include <stdint.h>
#include <time.h>

static uint64_t get_time_ms()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t) (ts.tv_sec * 1000ULL + ts.tv_nsec / 1000000ULL);
}

void game_constructor(Game* self, int height, int width)
{
    init_board(&self->board, height, width);
    snake_constructor(&self->snake, (Position){height / 2, width / 2});
    init_renderer();
    self->is_game_over = false;
    self->is_running = true;
    self->score = 0;
    spawn_fruit(&self->board, &self->snake);
}

void game_destructor(Game* self)
{
    snake_destructor(&self->snake);
    endwin();
}

void run(Game* self)
{
    const uint64_t tick_rate = 120;
    while (self->is_running && !self->is_game_over)
    {
        const uint64_t frame_start = get_time_ms();
        handle_input(self);
        update(self);

        if (self->is_running && !self->is_game_over)
            render(&self->board, &self->snake, self->score);

        const uint64_t elapsed = get_time_ms() - frame_start;

        if (elapsed < tick_rate)
            napms((int) (tick_rate - elapsed));
    }

    if (self->is_game_over)
        game_over(self->score);
}

void update(Game* self)
{
    if (!self->is_running && self->snake.current_direction == DIR_NONE)
        return;

    Position next_head_pos = get_next_head_pos(&self->snake);

    const bool will_eat = has_same_position(next_head_pos, self->board.fruit);

    snake_move(&self->snake, will_eat);
    if (is_out_of_bounds(&self->board, &self->snake) || has_self_collision(&self->snake))
    {
        self->is_game_over = true;
        return;
    }

    if (will_eat)
    {
        self->score += 10;
        spawn_fruit(&self->board, &self->snake);
    }
}

void handle_input(Game* game)
{
    InputAction input = poll_input();

    switch (input)
    {
        case MOVE_UP:
        {
            if (game->snake.current_direction != DIR_DOWN)
                game->snake.current_direction = DIR_UP;
            break;
        }
        case MOVE_LEFT:
        {
            if (game->snake.current_direction != DIR_RIGHT)
                game->snake.current_direction = DIR_LEFT;
            break;
        }
        case MOVE_DOWN:
        {
            if (game->snake.current_direction != DIR_UP)
                game->snake.current_direction = DIR_DOWN;
            break;
        }
        case MOVE_RIGHT:
        {
            if (game->snake.current_direction != DIR_LEFT)
                game->snake.current_direction = DIR_RIGHT;
            break;
        }
        case QUIT: game->is_running = false;
            break;
        case NONE: break;
    }
}
