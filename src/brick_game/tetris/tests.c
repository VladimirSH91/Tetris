#include <check.h>

#include "tetris_backend.h"

START_TEST(write_read_test) {
  int score_start = readHighScore();
  int score = score_start + 200;
  writeHighScore(score);
  int score_new = readHighScore();
  ck_assert_int_eq(score_new, score);
  exitGame();
}
END_TEST

START_TEST(scoring_test1) {
  Tetris *game = updateTetris();
  int row_count = 2;
  int score = game->info->score + 300;
  scoring(game, row_count);
  int score_new = 300;
  ck_assert_int_eq(score_new, score);
  exitGame();
}
END_TEST

START_TEST(scoring_test2) {
  Tetris *game = updateTetris();
  int row_count = 1;
  int score = game->info->score + 100;
  scoring(game, row_count);
  int score_new = 100;
  ck_assert_int_eq(score_new, score);
  exitGame();
}
END_TEST

START_TEST(scoring_test3) {
  Tetris *game = updateTetris();
  int row_count = 3;
  int score = game->info->score + 700;
  scoring(game, row_count);
  int score_new = 700;
  ck_assert_int_eq(score_new, score);
  ck_assert_int_eq(game->info->level, 2);
  exitGame();
}
END_TEST

START_TEST(scoring_test4) {
  Tetris *game = updateTetris();
  int row_count = 4;
  int score = game->info->score + 1500;
  scoring(game, row_count);
  int score_new = 1500;
  ck_assert_int_eq(score_new, score);
  ck_assert_int_eq(game->info->level, 3);
  exitGame();
}
END_TEST

START_TEST(init_game) {
  Tetris *game = updateTetris();
  initTetris(game);
  ck_assert_int_eq(game->info->level, 1);
  exitGame();
}
END_TEST

START_TEST(start_game) {
  Tetris *game = updateTetris();
  start();
  ck_assert_int_eq(game->gameState, SPAWN);
  exitGame();
}
END_TEST

START_TEST(game) {
  Tetris *game = updateTetris();
  newGame();
  ck_assert_int_eq(game->gameState, SPAWN);
  ck_assert_int_eq(game->info->level, 1);
  exitGame();
}
END_TEST

START_TEST(test_move_figure_right_no_collision) {
  Tetris *game = updateTetris();

  game->figure->x = 0;
  moveFigureRight();

  ck_assert_int_eq(game->figure->x, 1);
  exitGame();
}
END_TEST

START_TEST(test_move_figure_right_with_collision) {
  Tetris *game = updateTetris();
  updateNext(game->figure->block);
  game->figure->x = 10;

  int initial_position = game->figure->x;

  moveFigureRight();

  ck_assert_int_eq(game->figure->x, initial_position);
  exitGame();
}
END_TEST

START_TEST(test_move_figure_left_no_collision) {
  Tetris *game = updateTetris();
  game->figure->x = 5;

  moveFigureLeft();

  ck_assert_int_eq(game->figure->x, 4);
  exitGame();
}
END_TEST

START_TEST(test_move_figure_left_with_collision) {
  Tetris *game = updateTetris();
  updateNext(game->figure->block);

  game->figure->x = -1;

  moveFigureLeft();

  ck_assert_int_eq(game->figure->x, -1);
  exitGame();
}
END_TEST

START_TEST(test_rotate_figure_success) {
  Tetris *game = updateTetris();

  game->figure->block[0][0] = 1;
  game->figure->block[0][1] = 1;
  game->figure->block[1][0] = 1;
  game->figure->block[1][1] = 1;

  rotateFigure();

  ck_assert_int_eq(game->figure->block[0][0], 0);
  ck_assert_int_eq(game->figure->block[0][1], 0);
  ck_assert_int_eq(game->figure->block[1][0], 0);
  ck_assert_int_eq(game->figure->block[1][1], 0);
  exitGame();
}
END_TEST

START_TEST(test_update_figure) {
  Tetris *game = updateTetris();

  game->figure->block = createField(FIGURE_SIZE, FIGURE_SIZE);
  for (int i = 0; i < FIGURE_SIZE; ++i) {
    for (int j = 0; j < FIGURE_SIZE; ++j) {
      game->figure->block[i][j] =
          (i == 0 && j == 0) || (i == 1 && j == 0) ? 1 : 0;
    }
  }

  updateFigure(game);

  ck_assert_int_eq(game->figure->x, 3);
  ck_assert_int_eq(game->figure->y, -1);

  game->fixField[0][3] = 1;
  updateFigure(game);

  ck_assert_int_eq(game->figure->y, -1);
  exitGame();
}
END_TEST

START_TEST(test_figure_place) {
  Tetris *game = updateTetris();

  game->figure->block = createField(FIGURE_SIZE, FIGURE_SIZE);

  for (int i = 0; i < FIGURE_SIZE; ++i) {
    for (int j = 0; j < FIGURE_SIZE; ++j) {
      game->figure->block[i][j] =
          (i == 0 && j == 0) || (i == 1 && j == 0) ? 1 : 0;
    }
  }

  game->figure->x = 3;
  game->figure->y = 5;

  figurePlace(game);

  ck_assert_int_eq(game->fixField[5][3], 1);
  exitGame();
}
END_TEST

START_TEST(test_CurrentState) {
  Tetris *game = updateTetris();
  game->info->pause = 0;
  updateCurrentState();
  for (int i = 0; i < ROWS; ++i) {
    for (int j = 0; j < COLS; ++j) {
      ck_assert_int_eq(game->info->field[i][j], game->fixField[i][j]);
    }
  }
  exitGame();
}
END_TEST

START_TEST(test_move_down) {
  Tetris *game = updateTetris();
  initTetris(game);
  game->figure->y = 2;
  moveFigureDown();
  ck_assert_int_eq(game->figure->y, 3);
  exitGame();
}
END_TEST

START_TEST(test_move_down1) {
  Tetris *game = updateTetris();
  initTetris(game);
  game->figure->y = 20;
  updateNext(game->figure->block);
  moveFigureDown();
  ck_assert_int_eq(game->figure->y, 20);
  exitGame();
}
END_TEST

START_TEST(test_user_input) {
  Tetris *game = updateTetris();
  initTetris(game);
  userInput(Pause, false);
  ck_assert_int_eq(game->info->pause, 1);
}
END_TEST

int main(void) {
  Suite *s1 = suite_create("Tetris_test");
  TCase *tc1_1 = tcase_create("Tetris_test");
  SRunner *sr = srunner_create(s1);
  int nf;

  suite_add_tcase(s1, tc1_1);
  tcase_add_test(tc1_1, write_read_test);
  tcase_add_test(tc1_1, scoring_test1);
  tcase_add_test(tc1_1, scoring_test2);
  tcase_add_test(tc1_1, scoring_test3);
  tcase_add_test(tc1_1, scoring_test4);
  tcase_add_test(tc1_1, init_game);
  tcase_add_test(tc1_1, start_game);
  tcase_add_test(tc1_1, game);
  tcase_add_test(tc1_1, test_move_figure_right_no_collision);
  tcase_add_test(tc1_1, test_move_figure_right_with_collision);
  tcase_add_test(tc1_1, test_move_figure_left_no_collision);
  tcase_add_test(tc1_1, test_move_figure_left_with_collision);
  tcase_add_test(tc1_1, test_rotate_figure_success);
  tcase_add_test(tc1_1, test_update_figure);
  tcase_add_test(tc1_1, test_figure_place);
  tcase_add_test(tc1_1, test_CurrentState);
  tcase_add_test(tc1_1, test_move_down);
  tcase_add_test(tc1_1, test_move_down1);
  tcase_add_test(tc1_1, test_user_input);

  srunner_run_all(sr, CK_ENV);
  nf = srunner_ntests_failed(sr);
  srunner_free(sr);

  return nf == 0 ? 0 : 1;
}