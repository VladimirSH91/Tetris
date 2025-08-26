CC=gcc
CFLAGS=-Wall -Werror -Wextra -std=c11
SRC=brick_game/tetris/tetris_backend.c 
GUI=gui/cli/tetris_frontend.c
GCOV_FLAGS=-fprofile-arcs -ftest-coverage

ifeq ($(shell uname), Linux)
    LDFLAGS = -lm -lncurses -lcheck -lsubunit -lm -lrt -lpthread
endif
ifeq ($(shell uname), Darwin)
    LDFLAGS = -lm -lncurses
endif

all: install

install: tetris.o front.o
	$(CC) $(CFLAGS) -o tetris tetris_frontend.o tetris_backend.o $(LDFLAGS)

uninstall: clean

dvi:
	doxygen
	xdg-open ./docs/html/index.html

dist: 
	tar cvzf Tetris.tgz ./

test: lib_tetris.a
	$(CC) $(CFLAGS) brick_game/tetris/tests.c -L. lib_tetris.a  $(LDFLAGS) -o testing 
	make run_tests

lib_tetris.a: 
	$(CC) $(CFLAGS) -c $(SRC) $(LDFLAGS)
	ar rc lib_tetris.a *.o
	rm -rf *.o

tetris.a:
	ar rcs tetris.a *.o
	ranlib tetris.a

tetris.o:
	$(CC) $(CFLAGS) -c $(SRC)


front.o:
	$(CC) $(CFLAGS) -c $(GUI)

run_tests:
	./testing

gcov_report: test
	$(CC) $(CFLAGS) $(GCOV_FLAGS) brick_game/tetris/tests*.c brick_game/tetris/tetris_backend.c -L. lib_tetris.a -o testing $(LDFLAGS)
	make run_tests
	lcov -t test -o rep.info -c -d .
	genhtml rep.info --output-directory report
	genhtml -o report rep.info 
	open ./report/index.html

clean:
	rm -rf *.a *.o *.gcno *.gcda unit_test *.css *.html *.gcov *.info testing tetris report