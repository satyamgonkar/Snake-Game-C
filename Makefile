CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -Iinclude
SRC = src/main.c src/snake.c src/render.c src/input.c src/highscore.c
TEST_SRC = tests/test_snake.c src/snake.c src/highscore.c

.PHONY: all test clean

all: snake

snake: $(SRC) include/snake.h
	$(CC) $(CFLAGS) $(SRC) -o snake

test: $(TEST_SRC) include/snake.h
	$(CC) $(CFLAGS) $(TEST_SRC) -o test_snake
	./test_snake

clean:
	rm -f snake snake.exe test_snake test_snake.exe *.o
