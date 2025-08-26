#include "tetris_frontend.h"

void graph() {
  initscr();
  keypad(stdscr, TRUE);
  noecho();
  curs_set(0);
  cbreak();
  nodelay(stdscr, TRUE);
  start_color();

  init_color(COLOR_ORANGE, 1000, 396, 4);
  init_color(COLOR_PINC, 1000, 600, 796);

  init_pair(1, COLOR_RED, COLOR_BLACK);
  init_pair(2, COLOR_ORANGE, COLOR_BLACK);
  init_pair(3, COLOR_YELLOW, COLOR_BLACK);
  init_pair(4, COLOR_PINC, COLOR_BLACK);
  init_pair(5, COLOR_GREEN, COLOR_BLACK);
  init_pair(6, COLOR_BLUE, COLOR_BLACK);
  init_pair(7, COLOR_MAGENTA, COLOR_BLACK);
}

void printField(GameInfo_t info) {
  mvhline(0, 0, ACS_HLINE, COLS * 2 * 2 + 2);
  mvhline(ROWS + 1, 0, ACS_HLINE, COLS * 2 * 2 + 2);
  mvvline(1, 0, ACS_VLINE, ROWS);
  mvvline(1, COLS * 2 + 1, ACS_VLINE, ROWS);
  mvvline(1, COLS * 2 * 2 + 1, ACS_VLINE, ROWS);
  mvaddch(0, 0, ACS_ULCORNER);
  mvaddch(0, COLS * 2 * 2 + 1, ACS_URCORNER);
  mvaddch(ROWS + 1, 0, ACS_LLCORNER);
  mvaddch(ROWS + 1, COLS * 2 * 2 + 1, ACS_LRCORNER);
  mvaddch(0, COLS * 2 + 1, ACS_TTEE);
  mvaddch(ROWS + 1, COLS * 2 + 1, ACS_BTEE);

  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      int cell = info.field[i][j];
      if (cell != 0) {
        attron(COLOR_PAIR(cell));
        mvaddch(1 + i, 1 + j * 2, '[');
        mvaddch(1 + i, 1 + j * 2 + 1, ']');
        attroff(COLOR_PAIR(cell));
      }
    }
  }

  for (int i = 0; i < FIGURE_SIZE; i++) {
    for (int j = 0; j < FIGURE_SIZE; j++) {
      int cell = info.next[i][j];
      if (cell != 0) {
        attron(COLOR_PAIR(cell));
        mvaddch(15 + i, 31 + j * 2, '[');
        mvaddch(15 + i, 31 + j * 2 + 1, ']');
        attroff(COLOR_PAIR(cell));
      }
    }
  }

  mvprintw(9, 25, "Record: %d", info.high_score);
  mvprintw(11, 25, "Score: %d", info.score);
  mvprintw(13, 25, "Level: %d", info.level);
  mvprintw(15, 25, "Speed: %d", info.speed);
  mvprintw(17, 25, "Next:");
}

int setInput(int input) {
  int input_is_valid = 1;
  switch (input) {
    case 's':
      userInput(Start, false);
      break;
    case KEY_DOWN:
      userInput(Down, false);
      break;
    case KEY_LEFT:
      userInput(Left, false);
      break;
    case KEY_RIGHT:
      userInput(Right, false);
      break;
    case 'p':
      userInput(Pause, false);
      break;
    case 'q':
      userInput(Terminate, false);
      break;
    case ' ':
    case KEY_UP:
      userInput(Action, false);
      break;
    default:
      input_is_valid = 0;
      break;
  }

  return input_is_valid;
}

void Game() {
  int delay = 1;

  while (1) {
    // Получаем пользовательский ввод
    int input = getch();
    GameInfo_t info;

    // Если есть ввод, обрабатываем его
    if (input != ERR) {
      int input_is_valid = setInput(input);
      if (input == 'q') {
        break;  // Завершаем игру
      }
      if (input_is_valid) {
        // Обновляем состояние игры
        info = updateCurrentState();
        updateView(info);
      }

    } else {
      // Усыпляем игру на время, зависящее от скорости
      napms(delay);

      // Обновляем состояние игры
      info = updateCurrentState();
      updateView(info);
    }

    // Рассчитываем скорость на основе состояния игры
    delay = (14 - info.speed) * 50;
  }
}

void updateView(GameInfo_t info) {
  clear();
  printField(info);  // Вывод поля
  refresh();
}

int main() {
  graph();
  srand(time(NULL));
  // updateView();
  Game();
  // Освобождение ресурсов и завершение работы с ncurses
  endwin();

  return 0;
}