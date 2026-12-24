#include "snake.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>

static void set_cursor_visible(bool visible) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    if (GetConsoleCursorInfo(console, &info)) {
        info.bVisible = visible ? TRUE : FALSE;
        SetConsoleCursorInfo(console, &info);
    }
}

static bool prompt_replay(void) {
    while (_kbhit()) {
        (void)_getch();
    }
    for (;;) {
        int ch = _getch();
        if (ch == 'r' || ch == 'R') {
            return true;
        }
        if (ch == 'q' || ch == 'Q') {
            return false;
        }
    }
}
#else
#include <termios.h>
#include <unistd.h>

static void set_cursor_visible(bool visible) {
    printf(visible ? "\033[?25h" : "\033[?25l");
    fflush(stdout);
}

static bool prompt_replay(void) {
    struct termios oldt;
    struct termios newt;
    if (tcgetattr(STDIN_FILENO, &oldt) != 0) {
        int ch = getchar();
        return ch == 'r' || ch == 'R';
    }
    newt = oldt;
    newt.c_lflag &= (tcflag_t)~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    bool replay = false;
    for (;;) {
        int ch = getchar();
        if (ch == 'r' || ch == 'R') {
            replay = true;
            break;
        }
        if (ch == 'q' || ch == 'Q' || ch == EOF) {
            replay = false;
            break;
        }
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return replay;
}
#endif

int main(void) {
    srand((unsigned int)time(NULL));
    set_cursor_visible(false);

    int high_score = load_high_score(HIGHSCORE_FILE);
    bool keep_playing = true;

    while (keep_playing) {
        GameState state;
        if (!game_init(&state, high_score)) {
            set_cursor_visible(true);
            fprintf(stderr, "Failed to initialize game state.\n");
            return 1;
        }

        while (!state.game_over && !state.quit) {
            render_board(&state);
            sleep_ms(state.delay_ms);
            process_input(&state);
            if (!state.quit) {
                game_step(&state);
            }
        }

        if (state.high_score > high_score) {
            high_score = state.high_score;
            save_high_score(HIGHSCORE_FILE, high_score);
        }

        if (state.quit) {
            keep_playing = false;
        } else {
            render_game_over(&state);
            keep_playing = prompt_replay();
        }

        game_free(&state);
    }

    set_cursor_visible(true);
    puts("\nThanks for playing Snake Game in C!");
    return 0;
}
