# Snake Game in C

A classic terminal-based Snake game written in pure C11 with a linked-list snake body, non-blocking keyboard input, progressive speed scaling, collision detection, and persistent high-score storage.

## Features

- **Linked-List Snake Engine:** Dynamic `Segment` linked list (`src/snake.c`) grows on food consumption and frees all allocated memory cleanly on restart or exit.
- **Non-Blocking Controls:** Real-time keyboard handling supporting `W`/`A`/`S`/`D` and arrow keys (Windows via `<conio.h>` and POSIX terminals via `<termios.h>`).
- **Reverse-Direction Guard:** Ignores opposite-direction turns relative to the last committed tick direction so rapid key presses cannot trigger accidental self-reversals.
- **Progressive Speed Scaling:** Speeds up by `10ms` per food eaten (`170ms` down to `60ms`) while awarding `10` points per food.
- **Wall & Self-Collision Detection:** Detects boundary hits and body overlaps (allowing movement onto the vacating tail cell on non-eating ticks).
- **High-Score Persistence:** Saves and reloads the best score from `highscore.txt` (gitignored runtime data).
- **Instant Replay:** Game-over screen lets you press `R` to restart immediately or `Q` to quit cleanly.

## Controls

| Key | Action |
|-----|--------|
| `W` / `Up Arrow` | Move up |
| `S` / `Down Arrow` | Move down |
| `A` / `Left Arrow` | Move left |
| `D` / `Right Arrow` | Move right |
| `R` | Replay on Game Over screen |
| `Q` | Quit |

## Project Structure

```text
Snake-Game-C/
├── include/
│   └── snake.h          # Constants, structs, and module prototypes
├── src/
│   ├── main.c           # Game loop, cursor handling, replay/quit flow
│   ├── snake.c          # Linked-list movement, growth, food, collisions
│   ├── render.c         # Board rendering and game-over screen
│   ├── input.c          # Non-blocking keyboard input and frame sleep
│   └── highscore.c      # File-based high-score load/save
├── tests/
│   └── test_snake.c     # Automated unit tests for core mechanics
└── Makefile             # Build, test, and clean targets
```

## Build & Run

### Windows (MinGW `gcc`)

```powershell
gcc -Wall -Wextra -Werror -std=c11 -Iinclude src/main.c src/snake.c src/render.c src/input.c src/highscore.c -o snake.exe
.\snake.exe
```

### Linux / macOS (`gcc` + `make`)

```bash
make
./snake
```

Or compile directly without `make`:

```bash
gcc -Wall -Wextra -Werror -std=c11 -Iinclude src/main.c src/snake.c src/render.c src/input.c src/highscore.c -o snake
./snake
```

## Run Unit Tests

```powershell
gcc -Wall -Wextra -Werror -std=c11 -Iinclude tests/test_snake.c src/snake.c src/highscore.c -o test_snake.exe
.\test_snake.exe
```

On Linux / macOS:

```bash
make test
```

## License

Created by [Satyam Gonkar](https://github.com/satyamgonkar).
