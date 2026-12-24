#include "snake.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static void test_init_and_movement(void) {
    GameState state;
    assert(game_init(&state, -5));
    assert(state.length == INITIAL_LENGTH);
    assert(state.high_score == 0);
    assert(state.delay_ms == INITIAL_DELAY_MS);
    assert(!state.game_over);

    int start_x = state.head->x;
    int start_y = state.head->y;

    game_step(&state);
    assert(state.head->x == start_x + 1);
    assert(state.head->y == start_y);
    assert(state.length == INITIAL_LENGTH);

    game_free(&state);
    assert(state.head == NULL && state.tail == NULL && state.length == 0);
}

static void test_reverse_direction_guard(void) {
    GameState state;
    assert(game_init(&state, 0));

    /* Moving right: immediate left reversal must be ignored */
    game_set_direction(&state, DIR_LEFT);
    assert(state.pending_dir == DIR_RIGHT);

    /* Turning up is legal */
    game_set_direction(&state, DIR_UP);
    assert(state.pending_dir == DIR_UP);

    /* Rapid left key before next step is still opposite of current DIR_RIGHT */
    game_set_direction(&state, DIR_LEFT);
    assert(state.pending_dir == DIR_UP);

    game_step(&state);
    assert(state.dir == DIR_UP);
    assert(!state.game_over);

    game_free(&state);
}

static void test_food_growth_and_speed_scaling(void) {
    GameState state;
    assert(game_init(&state, 0));

    state.food.x = state.head->x + 1;
    state.food.y = state.head->y;

    game_step(&state);
    assert(!state.game_over);
    assert(state.length == INITIAL_LENGTH + 1);
    assert(state.score == POINTS_PER_FOOD);
    assert(state.high_score == POINTS_PER_FOOD);
    assert(state.delay_ms == INITIAL_DELAY_MS - SPEED_STEP_MS);
    assert(!game_point_on_snake(&state, state.food.x, state.food.y, true));

    game_free(&state);
}

static void test_wall_collision(void) {
    GameState state;
    assert(game_init(&state, 0));
    state.head->x = BOARD_WIDTH - 1;
    state.food.x = 0;
    state.food.y = 0;

    game_step(&state);
    assert(state.game_over);

    game_free(&state);
}

static void test_self_collision(void) {
    GameState state;
    assert(game_init(&state, 0));
    state.food.x = 0;
    state.food.y = 0;

    /* Grow snake to length 5 so head can loop into body */
    state.food.x = state.head->x + 1;
    state.food.y = state.head->y;
    game_step(&state);

    /* Move down, left, up into own body */
    state.food.x = 0;
    state.food.y = 0;
    game_set_direction(&state, DIR_DOWN);
    game_step(&state);
    game_set_direction(&state, DIR_LEFT);
    game_step(&state);
    game_set_direction(&state, DIR_UP);
    game_step(&state);
    assert(state.game_over);

    game_free(&state);
}

static void test_highscore_persistence(void) {
    const char *tmp_path = "test_highscore_tmp.txt";
    save_high_score(tmp_path, 140);
    assert(load_high_score(tmp_path) == 140);
    assert(remove(tmp_path) == 0);
    assert(load_high_score(tmp_path) == 0);
}

int main(void) {
    srand(42u);
    test_init_and_movement();
    test_reverse_direction_guard();
    test_food_growth_and_speed_scaling();
    test_wall_collision();
    test_self_collision();
    test_highscore_persistence();
    puts("ALL_SNAKE_TESTS_PASSED (6/6)");
    return 0;
}
