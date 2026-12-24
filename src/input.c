#include "snake.h"

#ifdef _WIN32
#include <conio.h>
#include <windows.h>

void sleep_ms(int ms) {
    if (ms > 0) {
        Sleep((DWORD)ms);
    }
}

void process_input(GameState *state) {
    while (_kbhit()) {
        int ch = _getch();
        if (ch == 0 || ch == 224) {
            int arrow = _getch();
            switch (arrow) {
                case 72: game_set_direction(state, DIR_UP);    break;
                case 80: game_set_direction(state, DIR_DOWN);  break;
                case 75: game_set_direction(state, DIR_LEFT);  break;
                case 77: game_set_direction(state, DIR_RIGHT); break;
                default: break;
            }
            continue;
        }

        switch (ch) {
            case 'w': case 'W': game_set_direction(state, DIR_UP);    break;
            case 's': case 'S': game_set_direction(state, DIR_DOWN);  break;
            case 'a': case 'A': game_set_direction(state, DIR_LEFT);  break;
            case 'd': case 'D': game_set_direction(state, DIR_RIGHT); break;
            case 'q': case 'Q': state->quit = true;                   break;
            default: break;
        }
    }
}
#else
#include <fcntl.h>
#include <stdio.h>
#include <termios.h>
#include <unistd.h>

void sleep_ms(int ms) {
    if (ms > 0) {
        usleep((useconds_t)ms * 1000u);
    }
}

static int read_key_nonblocking(void) {
    struct termios oldt;
    struct termios newt;
    if (tcgetattr(STDIN_FILENO, &oldt) != 0) {
        return -1;
    }
    newt = oldt;
    newt.c_lflag &= (tcflag_t)~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return ch;
}

void process_input(GameState *state) {
    int ch;
    while ((ch = read_key_nonblocking()) != EOF && ch >= 0) {
        if (ch == 27) {
            int next = read_key_nonblocking();
            if (next == '[') {
                int arrow = read_key_nonblocking();
                switch (arrow) {
                    case 'A': game_set_direction(state, DIR_UP);    break;
                    case 'B': game_set_direction(state, DIR_DOWN);  break;
                    case 'D': game_set_direction(state, DIR_LEFT);  break;
                    case 'C': game_set_direction(state, DIR_RIGHT); break;
                    default: break;
                }
            }
            continue;
        }

        switch (ch) {
            case 'w': case 'W': game_set_direction(state, DIR_UP);    break;
            case 's': case 'S': game_set_direction(state, DIR_DOWN);  break;
            case 'a': case 'A': game_set_direction(state, DIR_LEFT);  break;
            case 'd': case 'D': game_set_direction(state, DIR_RIGHT); break;
            case 'q': case 'Q': state->quit = true;                   break;
            default: break;
        }
    }
}
#endif
