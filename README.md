# C++ Raycaster

A Wolfenstein-style 3D raycaster built in C++ using SFML. Navigate a green labyrinth rendered entirely using raycasting — the same technique used in classic FPS games like Wolfenstein 3D.

## Preview

A first-person 3D view of a labyrinth rendered in two shades of green. Brighter walls are facing one direction, darker walls the other — giving the scene natural depth.

## How It Works

- A 2D grid map defines the labyrinth layout
- For every vertical column of pixels on screen, a ray is cast from the player's position
- The **DDA (Digital Differential Analysis)** algorithm steps each ray through the grid until it hits a wall
- The perpendicular distance to the wall is used to calculate how tall to draw that column
- Close walls = tall columns, far walls = short columns — creating the 3D illusion
- Two shades of green distinguish X-facing and Y-facing walls for added depth

## Controls

| Key | Action |
|-----|--------|
| W | Move forward |
| S | Move backward |
| A | Rotate left |
| D | Rotate right |

## How To Compile & Run

Make sure you have SFML installed and a C++ compiler (g++ recommended).

```bash
g++ -o raycaster main.cpp -lsfml-graphics -lsfml-window -lsfml-system
./raycaster
```

On Windows:
```bash
g++ -o raycaster main.cpp -lsfml-graphics -lsfml-window -lsfml-system
raycaster.exe
```

## Built With

- C++
- SFML
- DDA raycasting algorithm
- 2D rotation matrices for player turning
- Delta time for framerate independent movement

## Author

**masteroforder** — [github.com/masteroforder](https://github.com/masteroforder)
