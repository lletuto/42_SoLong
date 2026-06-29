# so_long — École 42

> A small 2D game built with the MiniLibX graphics library.

---

## Description

`so_long` is a top-down 2D game where the player must collect all collectibles on the map before reaching the exit. The game is rendered using the MiniLibX library, which provides a simple interface for opening windows, drawing images, and handling keyboard events.

---

## Gameplay

- Move the player using the `W A S D` or arrow keys
- Collect every item on the map
- Reach the exit to win
- Press `ESC` or close the window to quit
- The number of moves is printed to the terminal after each step

---

## Map format

Maps are passed as a `.ber` file argument:

```bash
./so_long maps/map.ber
```

### Valid map characters

| Character | Description |
|---|---|
| `0` | Empty floor |
| `1` | Wall |
| `C` | Collectible |
| `E` | Exit |
| `P` | Player starting position |

### Map rules

- Must be rectangular
- Must be fully enclosed by walls (`1`)
- Must contain exactly one `P`, at least one `C`, and exactly one `E`
- Must have a valid path from `P` to all `C` and to `E` (checked via flood fill)

Invalid maps print `Error` to stderr and exit.

---

## Files

| File | Description |
|---|---|
| `so_long.c` | Entry point, initialization |
| `map_parsing.c` | Map reading and validation |
| `flood_fill.c` | Path validity check |
| `render.c` | Drawing the map and sprites |
| `events.c` | Keyboard input and window hooks |
| `so_long.h` | Header |
| `Makefile` | Build rules |

---

## Compilation & Usage

```bash
make
./so_long maps/map.ber
```

---

## Dependencies

This project uses the **MiniLibX** library. Make sure it is installed or included in the project directory.

On Linux:
```bash
sudo apt-get install libxext-dev libxrandr-dev libx11-dev libbsd-dev libssl-dev
```

---

## École 42

Project completed as part of the École 42 curriculum. No bonus implemented. Graphics are handled entirely through MiniLibX with no external game engine.
