#ifndef SNAKE_H
#define SNAKE_H

#include <stdbool.h>

#define BOARD_WIDTH 32
#define BOARD_HEIGHT 18
#define INITIAL_LENGTH 4
#define INITIAL_DELAY_MS 170
#define MIN_DELAY_MS 60
#define SPEED_STEP_MS 10
#define POINTS_PER_FOOD 10
#define HIGHSCORE_FILE "highscore.txt"

typedef enum {
    DIR_UP = 0,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef struct Segment {
    int x;
    int y;
    struct Segment *next;
} Segment;

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Segment *head;
    Segment *tail;
    int length;
    Direction dir;
    Direction pending_dir;
    Point food;
    int score;
    int high_score;
    int delay_ms;
    bool game_over;
    bool quit;
} GameState;

/* Game lifecycle & movement (src/snake.c) */
bool game_init(GameState *state, int high_score);
void game_free(GameState *state);
void game_set_direction(GameState *state, Direction next_dir);
void game_step(GameState *state);
void game_spawn_food(GameState *state);
bool game_point_on_snake(const GameState *state, int x, int y, bool include_head);

/* High score persistence (src/highscore.c) */
int load_high_score(const char *path);
void save_high_score(const char *path, int score);

/* Rendering & input (src/render.c, src/input.c) */
void render_board(const GameState *state);
void render_game_over(const GameState *state);
void process_input(GameState *state);
void sleep_ms(int ms);
void clear_screen(void);

#endif /* SNAKE_H */
