//
// Created by zincronit on 12/10/26.
//

#include "Renderer.h"


void init_renderer()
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

InputAction poll_input()
{
    InputAction input_action = NONE;
    int input = ERR;
    while ((input = getch()) != ERR)
    {
        switch (input)
        {
            case KEY_UP:
            case '.': input_action = MOVE_UP;
                break;
            case KEY_LEFT:
            case 'o': input_action = MOVE_LEFT;
                break;
            case KEY_DOWN:
            case 'e': input_action = MOVE_DOWN;
                break;
            case KEY_RIGHT:
            case 'u': input_action = MOVE_RIGHT;
                break;
            case 'q': input_action = QUIT;
                break;
            default: break;
        }
    }
    return input_action;
}

void render(const Board* board, const Snake* snake, int score)
{
    erase();
    int rows = board->height;
    int cols = board->width;
    attron(COLOR_PAIR(3));
    for (int col = 0; col < (cols + 2) * 2; col++)
    {
        mvaddch(0, col, '#');
        mvaddch(rows + 1, col, '#');
    }

    for (int row = 1; row <= rows; row++)
    {
        mvprintw(row, 0, "##");
        mvprintw(row, (rows + 1) * 2, "##");
    }
    attroff(COLOR_PAIR(3));

    const Position fruit = board->fruit;
    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(fruit.x + 1, (fruit.y + 1) * 2, "@@");
    attroff(COLOR_PAIR(2) | A_BOLD);

    attron(COLOR_PAIR(1));
    Position head_pos = get_head_pos(snake);
    mvprintw(head_pos.x + 1, (head_pos.y + 1) * 2, "OO");
    Position* end = snake->body + snake->body_size;
    for (Position* current = snake->body + 1; current < end; current++)
    {
        mvprintw(current->x + 1, (current->y + 1) * 2, "[]");
    }
    attroff(COLOR_PAIR(1));

    mvprintw(rows + 2, 0, "Score: %d", score);
    refresh();
}

void game_over(int final_score)
{
    nodelay(stdscr, FALSE);
    erase();
    mvprintw(12, 12, "=====GAME OVER=====");
    mvprintw(13, 12, "Final score: %d", final_score);
    mvprintw(14, 12, "Press any key to exit...");
    refresh();
    getch();
}
