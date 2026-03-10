*This project has been created as part of the 42 curriculum by daflynn, akjoerse.*

# cub3D — My First RayCaster with miniLibX

## Description

cub3D is a 3D maze viewer built in C using ray-casting, inspired by the 1992 Id Software classic Wolfenstein 3D. The player navigates a first-person view through a maze defined by a `.cub` scene file, with textured walls, colored floor and ceiling, and smooth mouse and keyboard controls.

The core rendering uses the **Digital Differential Analysis (DDA)** algorithm: for each column of the screen, a ray is cast from the player's position into the map grid. When the ray hits a wall, the perpendicular distance is used to calculate the height of the wall slice to draw, producing the illusion of depth. Each wall face (North, South, East, West) is mapped to a different XPM texture, and side walls are darkened by a bitshift to add a basic shading effect.

**Bonuses implemented:**
- Wall collision detection (with directional margin projection)
- Minimap overlay (top-left corner, 8px per tile)
- Mouse look (pointer captured and warped to center on movement)

## Instructions

### Dependencies

The project builds MiniLibX from source (included in `minilibx/`). You will need the following system libraries:

```
sudo apt install libxext-dev libx11-dev
```

### Compilation

```bash
make        # builds cub3D
make clean  # removes object files
make fclean # removes object files and binary
make re     # full rebuild
```

### Usage

```bash
./cub3D maps/12x12.cub
```

The program takes a single `.cub` scene file as its argument. The file must define:
- `NO`, `SO`, `EA`, `WE` — paths to XPM wall textures for each cardinal direction
- `F` — floor color as `R,G,B`
- `C` — ceiling color as `R,G,B`
- A map grid (last section of the file) composed of `0` (floor), `1` (wall), and one of `N S E W` (player spawn + facing direction), surrounded by walls on all sides

**Example `.cub` file:**
```
NO textures/brickwall.xpm
SO textures/wall1.xpm
EA textures/wall2.xpm
WE textures/wall3.xpm

F 111,32,0
C 0,55,122

111111
100001
10N001
100001
111111
```

### Controls

| Key | Action |
|---|---|
| `W` / `S` | Move forward / backward |
| `A` / `D` | Strafe left / right |
| `←` / `→` | Rotate left / right |
| Mouse | Look left / right (when cursor is inside window) |
| `ESC` | Close and exit |
| Window ✕ | Close and exit |

## Resources

### Ray-casting & DDA

- [Lode's Raycasting Tutorial](https://lodev.org/cgtutor/raycasting.html) — the primary reference for the DDA algorithm, perpendicular wall distance, texture mapping, and the camera plane model used throughout this project
- [MiniLibX documentation (42)](https://harm-smits.github.io/42docs/libs/minilibx) — hooks, image buffers, XPM loading
- [Wikipedia — Digital Differential Analyzer](https://en.wikipedia.org/wiki/Digital_differential_analyzer_(graphics_algorithm))

### AI usage

Claude (Anthropic) was used during this project for the following tasks:

- **Debugging collision detection**: explaining why naive `int`-cast margin checking caused wall-sticking, and reasoning through direction-projected margin vectors as the fix
- **Parser architecture discussion**: talking through the two-pass design (meta then map) and edge cases such as empty lines between identifiers and ragged map rows of unequal length
- **Code review**: identifying the leading-space Norm issue in `raycasting_background.c` and flagging `//` inline comments in `input.c` and `minimap.c` as Norm violations
- **README structure**: generating this file according to the subject's Chapter VI requirements

All AI-generated content was reviewed, understood, and tested before being incorporated. No function bodies were copied blindly.
