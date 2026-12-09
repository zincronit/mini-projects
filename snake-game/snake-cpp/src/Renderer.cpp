//
// Created by zincronit on 12/8/26.
//

#include "Renderer.hpp"

Renderer::Renderer()
{
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    if (has_colors())
    {
        start_color();
        use_default_colors();
        init_pair(1, COLOR_GREEN, -1);
        init_pair(2, COLOR_RED, -1);
        init_pair(3, COLOR_CYAN, -1);
    }
}

Renderer::~Renderer() { endwin(); }

InputAction Renderer::poll_input()
{
    InputAction action = InputAction::NONE;
    int ch = ERR;
    while ((ch = getch()) != ERR)
    {
        switch (ch)
        {
            case KEY_UP:
            case '.': action = InputAction::MOVE_UP;
                break;
            case KEY_LEFT:
            case 'o': action = InputAction::MOVE_LEFT;
                break;
            case KEY_DOWN:
            case 'e': action = InputAction::MOVE_DOWN;
                break;
            case KEY_RIGHT:
            case 'u': action = InputAction::MOVE_RIGHT;
                break;
            case 'q': action = InputAction::QUIT;
                break;
            default: break;
        }
    }
    return action;
}

void Renderer::render(const class Board& board, const class Snake& snake, int score)
{
    erase();
    const int rows = board.get_height();
    const int cols = board.get_width();
    attron(COLOR_PAIR(3));
    for (int col = 0; col < (cols + 2) * 2; col++)
    {
        mvaddch(0, col, '#');
        mvaddch(rows + 1, col, '#');
    }

    for (int row = 1; row <= rows; row++)
    {
        mvprintw(row, 0, "##");
        mvprintw(row, (cols + 1) * 2, "##");
    }
    attroff(COLOR_PAIR(3));

    const struct Position fruit = board.get_fruit();
    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(fruit.x + 1, (fruit.y + 1) * 2, "@@");
    attroff(COLOR_PAIR(2) | A_BOLD);

    attron(COLOR_PAIR(1));
    for (auto segment: snake.get_body())
    {
        mvprintw(segment.x + 1, (segment.y + 1) * 2, "[]");
    }
    const Position head = snake.get_head_pos();
    mvprintw(head.x + 1, (head.y + 1) * 2, "00");
    attroff(COLOR_PAIR(1));

    mvprintw(rows + 2, 0, "Score: %d", score);
    refresh();
}

void Renderer::render_game_over(int final_score)
{
    nodelay(stdscr, FALSE);
    erase();
    mvprintw(2, 4, "=====GAME OVER=====");
    mvprintw(4, 4, "Final score: %d", final_score);
    mvprintw(6, 4, "Press any key to exit...");
    refresh();
    getch();
}
