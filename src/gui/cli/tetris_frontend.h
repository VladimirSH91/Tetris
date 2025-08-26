#ifndef TETRIS_FRONTEND_
#define TETRIS_FRONTEND_

#include <time.h>
#include <ncurses.h>
#include <unistd.h>


#include "../../brick_game/tetris/tetris_backend.h"


#define COLOR_ORANGE 25
#define COLOR_PINC 26

void graph();
int setInput(int input);
void printField(GameInfo_t info);
void updateView(GameInfo_t info);

#endif