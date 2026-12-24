#include "snake.h"

#include <stdlib.h>

static Segment *alloc_segment(int x, int y) {
    Segment *seg = (Segment *)malloc(sizeof(Segment));
    if (!seg) {
        return NULL;
    }
    seg->x = x;
    seg->y = y;
    seg->next = NULL;
    return seg;
}

bool game_point_on_snake(const GameState *state, int x, int y, bool include_head) {
    const Segment *cur = include_head ? state->head : (state->head ? state->head->next : NULL);
    while (cur != NULL) {
        if (cur->x == x && cur->y == y) {
            return true;
        }
        cur = cur->next;
    }
    return false;
}

bool game_init(GameState *state, int high_score) {
    state->head = NULL;
    state->tail = NULL;
    state->length = 0;
    state->dir = DIR_RIGHT;
    state->pending_dir = DIR_RIGHT;
    state->score = 0;
    state->high_score = high_score;
    state->delay_ms = INITIAL_DELAY_MS;
    state->game_over = false;
    state->quit = false;

    int start_x = BOARD_WIDTH / 2;
    int start_y = BOARD_HEIGHT / 2;

    for (int i = 0; i < INITIAL_LENGTH; ++i) {
        Segment *seg = alloc_segment(start_x - i, start_y);
        if (!seg) {
            game_free(state);
            return false;
        }
        if (!state->head) {
            state->head = seg;
            state->tail = seg;
        } else {
            state->tail->next = seg;
            state->tail = seg;
        }
        state->length++;
    }

    state->food.x = (start_x + 5) % BOARD_WIDTH;
    state->food.y = start_y;
    return true;
}

void game_free(GameState *state) {
    Segment *cur = state->head;
    while (cur != NULL) {
        Segment *next = cur->next;
        free(cur);
        cur = next;
    }
    state->head = NULL;
    state->tail = NULL;
    state->length = 0;
}

void game_set_direction(GameState *state, Direction next_dir) {
    state->pending_dir = next_dir;
}

void game_spawn_food(GameState *state) {
    int max_attempts = BOARD_WIDTH * BOARD_HEIGHT;
    for (int i = 0; i < max_attempts; ++i) {
        int x = rand() % BOARD_WIDTH;
        int y = rand() % BOARD_HEIGHT;
        if (!game_point_on_snake(state, x, y, true)) {
            state->food.x = x;
            state->food.y = y;
            return;
        }
    }
}

static bool hits_self(const GameState *state, int next_x, int next_y, bool ate_food) {
    const Segment *cur = state->head;
    while (cur != NULL) {
        if (!ate_food && cur == state->tail) {
            break;
        }
        if (cur->x == next_x && cur->y == next_y) {
            return true;
        }
        cur = cur->next;
    }
    return false;
}

void game_step(GameState *state) {
    if (state->game_over || !state->head) {
        return;
    }

    state->dir = state->pending_dir;
    int next_x = state->head->x;
    int next_y = state->head->y;

    switch (state->dir) {
        case DIR_UP:    next_y--; break;
        case DIR_DOWN:  next_y++; break;
        case DIR_LEFT:  next_x--; break;
        case DIR_RIGHT: next_x++; break;
    }

    if (next_x < 0 || next_x >= BOARD_WIDTH || next_y < 0 || next_y >= BOARD_HEIGHT) {
        state->game_over = true;
        return;
    }

    bool ate_food = (next_x == state->food.x && next_y == state->food.y);
    if (hits_self(state, next_x, next_y, ate_food)) {
        state->game_over = true;
        return;
    }

    Segment *new_head = alloc_segment(next_x, next_y);
    if (!new_head) {
        state->game_over = true;
        return;
    }
    new_head->next = state->head;
    state->head = new_head;
    state->length++;

    if (ate_food) {
        state->score += POINTS_PER_FOOD;
        if (state->score > state->high_score) {
            state->high_score = state->score;
        }
        if (state->delay_ms > MIN_DELAY_MS) {
            state->delay_ms -= SPEED_STEP_MS;
            if (state->delay_ms < MIN_DELAY_MS) {
                state->delay_ms = MIN_DELAY_MS;
            }
        }
        game_spawn_food(state);
        return;
    }

    /* Trim tail segment on normal move */
    Segment *cur = state->head;
    while (cur->next && cur->next != state->tail) {
        cur = cur->next;
    }
    if (cur->next == state->tail) {
        free(state->tail);
        cur->next = NULL;
        state->tail = cur;
        state->length--;
    }
}
