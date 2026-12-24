# Snake Game in C

A classic terminal-based Snake game written in C.

## Controls

| Key | Action |
|-----|--------|
| `W` / `Up Arrow` | Move up |
| `S` / `Down Arrow` | Move down |
| `A` / `Left Arrow` | Move left |
| `D` / `Right Arrow` | Move right |
| `R` | Replay after Game Over |
| `Q` | Quit |

## Build & Run

### Windows (MinGW `gcc`)

```powershell
gcc -Wall -Wextra -Werror -std=c11 -Iinclude src/main.c src/snake.c src/render.c src/input.c src/highscore.c -o snake.exe
.\snake.exe
```

### Linux / macOS

```bash
gcc -Wall -Wextra -Werror -std=c11 -Iinclude src/main.c src/snake.c src/render.c src/input.c src/highscore.c -o snake
./snake
```

## Notes

- Your best score is saved locally in `highscore.txt`.
- Created by [Satyam Gonkar](https://github.com/satyamgonkar).
