#include "snake.h"

#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
void clear_screen(void) {
    COORD top_left = {0, 0};
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(console, top_left);
}

static void clear_full_screen(void) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    COORD top_left = {0, 0};
    DWORD written = 0;
    if (GetConsoleScreenBufferInfo(console, &csbi)) {
        DWORD cells = (DWORD)csbi.dwSize.X * (DWORD)csbi.dwSize.Y;
        FillConsoleOutputCharacterA(console, ' ', cells, top_left, &written);
        FillConsoleOutputAttribute(console, csbi.wAttributes, cells, top_left, &written);
    }
    SetConsoleCursorPosition(console, top_left);
}
#else
void clear_screen(void) {
    printf("\033[H\033[J");
}

static void clear_full_screen(void) {
    clear_screen();
}
#endif

static char cell_char(const GameState *state, int x, int y) {
    if (state->head && state->head->x == x && state->head->y == y) {
        return '@';
    }
    if (game_point_on_snake(state, x, y, false)) {
        return 'o';
    }
    if (state->food.x == x && state->food.y == y) {
        return '*';
    }
    return ' ';
}

void render_board(const GameState *state) {
    clear_screen();
    printf("==================================\n");
    printf("   SNAKE GAME IN C  |  Score: %-4d\n", state->score);
    printf("   High Score: %-4d |  Speed: %-3dms\n", state->high_score, state->delay_ms);
    printf("==================================\n");

    putchar('+');
    for (int x = 0; x < BOARD_WIDTH; ++x) {
        putchar('-');
    }
    puts("+");

    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        putchar('|');
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            putchar(cell_char(state, x, y));
        }
        puts("|");
    }

    putchar('+');
    for (int x = 0; x < BOARD_WIDTH; ++x) {
        putchar('-');
    }
    puts("+");
    puts("Controls: W/A/S/D or Arrows | Q: Quit");
    fflush(stdout);
}

void render_game_over(const GameState *state) {
    clear_full_screen();
    puts("==================================");
    puts("            GAME OVER             ");
    puts("==================================");
    printf("  Final Score : %d\n", state->score);
    printf("  High Score  : %d\n", state->high_score);
    printf("  Snake Length: %d\n", state->length);
    puts("----------------------------------");
    puts("  Press R to replay or Q to quit.");
    fflush(stdout);
}
