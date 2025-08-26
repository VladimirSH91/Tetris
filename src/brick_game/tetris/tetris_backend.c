#include "tetris_backend.h"

int **createField(int rows, int cols) {
  int **field = (int **)calloc(rows, sizeof(int *));
  for (int i = 0; i < rows; ++i) {
    field[i] = (int *)calloc(cols, sizeof(int));
  }

  return field;
}

void freeField(int **field, int rows) {
  if (field) {
    for (int i = 0; i < rows; ++i) {
      free(field[i]);
    }

    free(field);
  }
}

TetFigure *createFigure() {
  TetFigure *figure = (TetFigure *)calloc(1, sizeof(TetFigure));
  figure->block = createField(FIGURE_SIZE, FIGURE_SIZE);
  return figure;
}

UserAction_t *createUserAction(UserAction_t action) {
  UserAction_t *userAction = (UserAction_t *)calloc(1, sizeof(UserAction_t));
  *userAction = action;
  return userAction;
}

void freeFigure(TetFigure *figure) {
  freeField(figure->block, FIGURE_SIZE);
  figure->block = NULL;
  free(figure);
}

int collision() {
  Tetris *game = updateTetris();
  int check = 0;
  for (int i = 0; i < FIGURE_SIZE; ++i) {
    for (int j = 0; j < FIGURE_SIZE; ++j) {
      if (game->figure->block[i][j]) {
        int cy = i + game->figure->y;
        int cx = j + game->figure->x;
        if (cy >= ROWS || cx < 0 || cx >= COLS ||
            (cy >= 0 && game->fixField[cy][cx])) {
          check = 1;
          break;
        }
      }
    }
  }

  return check;
}

void dellLine(int line, int **field) {
  for (int i = line; i > 0; i--) {
    for (int j = 0; j < COLS; j++) {
      field[i][j] = field[i - 1][j];
    }
  }
}

void updateFigure() {
  Tetris *game = updateTetris();
  free(game->figure->block);
  game->figure->block = game->info->next;
  game->info->next = createField(FIGURE_SIZE, FIGURE_SIZE);
  updateNext(game->info->next);
  game->figure->x = 3;
  game->figure->y = -1;
  while (collision()) {
    game->figure->y--;
  }
}

void figurePlace() {
  Tetris *game = updateTetris();

  for (int i = 0; i < FIGURE_SIZE; ++i) {
    for (int j = 0; j < FIGURE_SIZE; ++j) {
      if (game->figure->block[i][j]) {
        int uy = i + game->figure->y;
        int ux = j + game->figure->x;
        if (uy >= 0 && uy < ROWS && ux >= 0 && ux < COLS) {
          game->fixField[uy][ux] = game->figure->block[i][j];
        }
      }
    }
  }
}

int readHighScore() {
  int high_score = 0;
  FILE *file = fopen("score.txt", "r+");
  if (file) {
    fscanf(file, "%d", &high_score);
    fclose(file);
  }
  return high_score;
}

void writeHighScore(int high_score) {
  if (!high_score) return;

  FILE *file = fopen("score.txt", "w+");
  if (file) {
    fprintf(file, "%d", high_score);
    fclose(file);
  }
}

void scoring(Tetris *game, int row_count) {
  if (row_count == 1) {
    game->info->score += 100;
  } else if (row_count == 2) {
    game->info->score += 300;
  } else if (row_count == 3) {
    game->info->score += 700;
  } else if (row_count >= 4) {
    game->info->score += 1500;
  }

  game->info->level = 1 + game->info->score / 600;
  game->info->speed = game->info->level;
  if (game->info->high_score < game->info->score)
    game->info->high_score = game->info->score;
}

int lineIsEmpty(int **field, int row) {
  int result = 1;
  for (int col = 0; col < COLS; col++) {
    int block = field[row][col];
    if (block != 0) result = 0;
  }
  return result;
}

int lineIsFill(int **field, int row) {
  int result = 1;
  for (int col = 0; col < COLS; col++) {
    int block = field[row][col];
    if (block == 0) result = 0;
  }
  return result;
}

int lineCount(int **field) {
  int count = 0;
  for (int i = 0; i < ROWS; ++i) {
    while (lineIsFill(field, i) != 0) {
      dellLine(i, field);
      count++;
    }
  }

  return count;
}

void updateNext(int **field) {
  int block_type = rand() % 7 + 1;
  switch (block_type) {
    case 1:  // I-образная фигура    **
      field[2][0] = block_type;
      field[2][1] = block_type;
      field[2][2] = block_type;
      field[2][3] = block_type;
      break;
    case 2:  // J-образная фигура     **
      field[1][2] = block_type;
      field[1][3] = block_type;
      field[2][2] = block_type;
      field[3][2] = block_type;
      break;
    case 3:  // L-образная фигура     **
      field[1][1] = block_type;
      field[1][2] = block_type;
      field[2][2] = block_type;
      field[3][2] = block_type;
      break;
    case 4:  // O-образная фигура
      field[1][1] = block_type;
      field[1][2] = block_type;
      field[2][1] = block_type;
      field[2][2] = block_type;
      break;
    case 5:  // S-образная фигура   **
      field[1][2] = block_type;
      field[1][3] = block_type;
      field[2][1] = block_type;
      field[2][2] = block_type;
      break;
    case 6:  // T-образная фигура   **
      field[1][2] = block_type;
      field[2][1] = block_type;
      field[2][2] = block_type;
      field[3][2] = block_type;
      break;
    case 7:  // Z-образная фигура   **
      field[1][1] = block_type;
      field[1][2] = block_type;
      field[2][2] = block_type;
      field[2][3] = block_type;
      break;
  }
}

void rotateFigure() {
  Tetris *game = updateTetris();
  if (game->figure->block[2][2] == 4) return;

  int **temp_matrix = createField(FIGURE_SIZE, FIGURE_SIZE);

  for (int i = 0; i < FIGURE_SIZE; ++i) {
    for (int j = 0; j < FIGURE_SIZE; ++j) {
      temp_matrix[i][j] = game->figure->block[i][j];
    }
  }

  int temp;

  for (int i = 0; i < FIGURE_SIZE; ++i) {
    for (int j = i + 1; j < FIGURE_SIZE; ++j) {
      temp = game->figure->block[i][j];
      game->figure->block[i][j] = game->figure->block[j][i];
      game->figure->block[j][i] = temp;
    }
  }

  for (int i = 0; i < FIGURE_SIZE; ++i) {
    for (int j = 0; j < 2; ++j) {
      temp = game->figure->block[i][j];
      game->figure->block[i][j] = game->figure->block[i][FIGURE_SIZE - j - 1];
      game->figure->block[i][FIGURE_SIZE - j - 1] = temp;
    }
  }

  if (collision()) {
    freeField(game->figure->block, FIGURE_SIZE);
    game->figure->block = temp_matrix;
  } else {
    freeField(temp_matrix, FIGURE_SIZE);
  }
}

void initTetris(Tetris *game) {
  game->info = (GameInfo_t *)calloc(1, sizeof(GameInfo_t));
  game->info->field = createField(ROWS, COLS);
  game->info->next = createField(FIGURE_SIZE, FIGURE_SIZE);
  updateNext(game->info->next);
  game->fixField = createField(ROWS, COLS);
  game->figure = createFigure();
  game->info->high_score = readHighScore();
  game->gameState = START;
  game->userAction = NULL;
  game->info->score = 0;
  game->info->speed = 1;
  game->info->pause = 0;
  game->info->level = 1;
  game->is_init = 1;
}

void updateField(Tetris *game) {
  if (!game->is_init) return;

  if (game->info->field) freeField(game->info->field, ROWS);
  game->info->field = createField(ROWS, COLS);

  for (int i = 0; i < ROWS; ++i) {
    for (int j = 0; j < COLS; ++j) {
      game->info->field[i][j] = game->fixField[i][j];
    }
  }

  for (int i = 0; i < FIGURE_SIZE; ++i) {
    for (int j = 0; j < FIGURE_SIZE; ++j) {
      if (game->figure->block[i][j]) {
        int uy = i + game->figure->y;
        int ux = j + game->figure->x;
        if (uy >= 0 && uy < ROWS && ux >= 0 && ux < COLS) {
          game->info->field[uy][ux] = game->figure->block[i][j];
        }
      }
    }
  }
}

GameInfo_t updateCurrentState() {
  Tetris *game = updateTetris();
  if (!game->info->pause) {
    sigact();
    updateField(game);
  }

  return *game->info;
}

Tetris *updateTetris() {
  static Tetris game;
  if (!game.is_init) {
    initTetris(&game);
  }

  return &game;
}

void userInput(UserAction_t action, bool hold) {
  if (hold) return;

  Tetris *game = updateTetris();
  if (action == Pause) {
    game->info->pause = !game->info->pause;
  } else if (action == Terminate) {
    exitGame();
  } else {
    if (game->userAction) {
      *game->userAction = action;
    } else {
      game->userAction = createUserAction(action);
    }
  }
}

ptrfunc fsm_table[5][8] = {
    {start, NULL, NULL, NULL, NULL, NULL, NULL, NULL},
    {NULL, spawn, NULL, NULL, NULL, NULL, NULL, NULL},
    {NULL, moveFigureDown, NULL, moveFigureLeft, moveFigureRight, NULL,
     moveFigureDown, rotateFigure},
    {newGame, NULL, NULL, NULL, NULL, NULL, NULL, NULL}};

void sigact() {
  ptrfunc act = NULL;
  Tetris *game = updateTetris();

  if (!game->userAction) {
    game->userAction = createUserAction(Pause);
  }

  act = fsm_table[game->gameState][*game->userAction];

  free(game->userAction);
  game->userAction = NULL;

  if (act) act();
}

void start() {
  Tetris *game = updateTetris();
  game->gameState = SPAWN;
}

void newGame() {
  Tetris *game = updateTetris();
  if (game->fixField) free(game->fixField);
  game->fixField = createField(ROWS, COLS);
  if (game->figure->block) free(game->figure->block);
  game->figure->block = createField(FIGURE_SIZE, FIGURE_SIZE);
  game->info->score = 0;
  game->info->speed = 1;
  game->info->pause = 0;
  game->info->level = 1;
  game->gameState = SPAWN;
}

void spawn() {
  Tetris *game = updateTetris();
  updateFigure();
  game->gameState = MOVING;
}

void moveFigureDown() {
  Tetris *game = updateTetris();
  game->figure->y++;
  if (collision()) {
    game->figure->y--;
    figurePlace(game);
    int count = lineCount(game->fixField);
    scoring(game, count);
    dellLine(count, game->fixField);
    if (lineIsEmpty(game->fixField, 0)) {
      game->gameState = SPAWN;
    } else {
      game->info->speed = 0;
      game->gameState = GAMEOVER;
    }
  }
}

void moveFigureRight() {
  Tetris *game = updateTetris();
  game->figure->x++;
  if (collision()) {
    game->figure->x--;
  }
}

void moveFigureLeft() {
  Tetris *game = updateTetris();
  game->figure->x--;
  if (collision()) {
    game->figure->x++;
  }
}

void exitGame() {
  Tetris *game = updateTetris();
  writeHighScore(game->info->high_score);
  freeFigure(game->figure);
  game->figure = NULL;
  freeField(game->fixField, ROWS);
  game->fixField = NULL;
  freeField(game->info->field, ROWS);
  game->info->field = NULL;
  freeField(game->info->next, FIGURE_SIZE);
  game->info->next = NULL;
  free(game->userAction);
  game->userAction = NULL;
  game->is_init = 0;
}