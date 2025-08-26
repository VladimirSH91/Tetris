#ifndef TETRIS_BACKEND
#define TETRIS_BACKEND

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
// #include <time.h>

// #define TICK_START 30
#define ROWS 20
#define COLS 10
#define FIGURE_SIZE 5

typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action
} UserAction_t;

typedef struct {
  int **field;     // 8
  int **next;      // 8
  int score;       // 4
  int high_score;  // 4
  int level;       // 4
  int speed;       // 4
  int pause;       // 4
} GameInfo_t;

typedef struct {
  int **block;
  int x;
  int y;
} TetFigure;

typedef struct {
  int **block;
} TetField;

typedef enum
{
    START = 0,
    SPAWN,
    MOVING,
    GAMEOVER
} TetState;

typedef void (*ptrfunc)();

typedef struct {
  GameInfo_t *info;
  TetFigure *figure;
  int **fixField;
  TetState gameState;
  UserAction_t *userAction;
  int is_init;
} Tetris;

GameInfo_t updateCurrentState();
void userInput(UserAction_t action, bool hold);

Tetris *updateTetris();

void initTetris(Tetris *game);
int **createField(int rows, int cols);
void freeField(int **field, int rows);
void updateField(Tetris *game);
TetFigure *createFigure();
Tetris *createGame();
void updateNext(int **field);
void updateFigure();
void freeGame(Tetris *game);
void freeFigure(TetFigure *figure);
void moveFigureDown();
void moveFigureRight();
void moveFigureLeft();
int collision();
void rotateFigure();
void dellLine(int line, int **field);
int lineCount(int **field);
int lineIsEmpty(int **field, int row);
int lineIsFill(int **field, int row);
void figurePlace();

// bonus
int readHighScore();
void writeHighScore(int score);
void scoring(Tetris *game, int row_count);


void sigact();
void start();
void spawn();
void newGame();
void exitGame();

#endif