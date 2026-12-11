//
// Created by zincronit on 12/9/26.
//

#include "Game.h"

int main()
{
    srand((unsigned int) time(nullptr));
    Game game;
    game_constructor(&game, 30, 30);
    run(&game);
    game_destructor(&game);
    return 0;
}
