*This project has been created as part of the 42 curriculum by rlarbi, boschwie.*

# cub3D (Minecraft Edition)

<!-- Screenshot: save a capture of the game as assets/screenshot.png at the repository root, then uncomment the line below.
![cub3D running the Nether map](assets/screenshot.png)
-->

## Description

**cub3D** is a graphical project from the 42 curriculum inspired by **Wolfenstein 3D** and built on **raycasting**.
The goal is a small real-time 3D engine written in C with **MiniLibX**, in which the player walks through a world described by a `.cub` configuration file.

We gave it a **Minecraft-inspired theme**, with custom textures and several maps based on Minecraft's dimensions, while respecting every cub3D constraint.

The repository contains two versions of the project:

- **Mandatory**: the feature set required by the subject.
- **Bonus**: extra features such as a minimap, mouse look, doors, animated walls, portals and sound.

---

## Theme: Minecraft

We created **three maps**, each based on a Minecraft dimension:

- **⛏ Mine**: a classic mining environment
- **🔥 Nether**: a dark, hostile atmosphere
- **🐉 End**: a minimalist and mysterious dimension, with portals

Each map has its own `.cub` file and textures, and is available in both versions under `maps/`:

- `maps/mine.cub`
- `maps/nether.cub`
- `maps/end.cub`

---

## Features

### Mandatory
- Raycasting-based 3D rendering (DDA)
- Different wall textures for each direction (NO / SO / WE / EA)
- Floor and ceiling colours
- `.cub` file parsing with map validation (closed map, single player start, valid characters)
- Smooth movement with wall collisions, and camera rotation with the keyboard
- Hotbar shown at the bottom of the screen
- Clean exit with <kbd>Esc</kbd> or the window's close button

### Bonus
- **Minimap** with the player's field of view
- **Mouse** camera rotation
- **Doors** that open and close (`D` on the map)
- **Animated walls** (`A` on the map)
- **Portals** on the End map that teleport the player to the next portal
- **Background music and sound effects** (doors, portals)
- **Pause / resume**

---

## Instructions

### Requirements

- Linux
- `cc` and `make`
- X11 development libraries: `libx11-dev`, `libxext-dev`, `libbsd-dev` (Debian/Ubuntu package names)
- `git` and internet access: the Makefile downloads [MiniLibX](https://github.com/42Paris/minilibx-linux) on the first build
- Optional, for sound in the bonus: `paplay` (PulseAudio or PipeWire)

### Build

Each version has its own Makefile:

```bash
cd Bonus        # or: cd Mandatory
make
```

### Run

```bash
./cub3d maps/nether.cub
```

Other maps:

```bash
./cub3d maps/mine.cub
./cub3d maps/end.cub
```

Or build and run in one step:

```bash
make run                       # runs maps/nether.cub
make run ARGS=maps/end.cub     # runs another map
```

---

## Controls

| Key | Action |
| :-- | :----- |
| <kbd>W</kbd> / <kbd>↑</kbd> | Move forward |
| <kbd>S</kbd> / <kbd>↓</kbd> | Move backward |
| <kbd>A</kbd> / <kbd>D</kbd> | Strafe left / right |
| <kbd>←</kbd> / <kbd>→</kbd> | Turn the camera |
| Mouse | Turn the camera (bonus) |
| <kbd>E</kbd> | Open or close a door (bonus) |
| <kbd>P</kbd> | Pause / resume (bonus) |
| <kbd>Esc</kbd> or close button | Quit |

Movement keys follow a QWERTY layout.

---

## Project structure

```
.
├── Mandatory/
│   ├── Makefile
│   ├── assets/       Textures
│   ├── inc/
│   ├── src/
│   ├── maps/
│   └── libft/
├── Bonus/
│   ├── Makefile
│   ├── assets/       Textures, animations, sounds
│   ├── inc/
│   ├── src/
│   │   ├── core/        Start-up, error handling, cleanup
│   │   ├── parsing/     .cub file and map validation
│   │   ├── game/        Player, input, doors, portals
│   │   ├── rendering/   Raycasting, textures, minimap, hotbar
│   │   └── utils/
│   ├── maps/
│   └── libft/
└── README.md
```

---

## How it works

### Parsing and map
- **Configuration first**: the file is read line by line; texture paths and RGB colours are parsed before the map.
- **Map collection**: the map lines are gathered, then padded with spaces into a rectangular grid.
- **Validation**: every required setting must be present, there must be exactly one player start, the map must be closed (no gap through spaces), and only valid characters may appear.

### Raycasting
Walls are drawn one screen column at a time with **DDA** (Digital Differential Analyzer):

1. Compute the ray direction from the player's direction and the camera plane.
2. Compute the initial side distances and the distance between grid lines.
3. Step cell by cell along X or Y until the ray hits a wall, door or animated tile.
4. Use the perpendicular distance (which avoids the fisheye effect) to get the wall's height on screen.
5. Pick the texture column from the exact hit position and draw the vertical stripe.

### Each frame
1. Input updates the player's position, direction and actions.
2. Every screen column is raycast and drawn into an off-screen image.
3. Floor and ceiling are filled with their colours.
4. Animated walls move to their next frame on a timer.
5. The hotbar and, in the bonus, the minimap (the grid, the player and their field of view) are drawn on top.
6. The finished image is pushed to the window with `mlx_put_image_to_window`.

---

## Resources

- [Raycasting tutorial, Lode Vandevenne](https://lodev.org/cgtutor/raycasting.html)
- [MiniLibX documentation](https://harm-smits.github.io/42docs/libs/minilibx)
- [Wolfenstein 3D on Wikipedia](https://en.wikipedia.org/wiki/Wolfenstein_3D)
- [Raycasting explained with GIFs](https://www.lexaloffle.com/bbs/?tid=40619)

---

## AI Usage

AI tools were used **only as a learning aid**, mainly to:

- Organise the project and split the workload
- Understand and apply the maths used in raycasting
- Clarify trigonometry (angles, distances, vectors)
- Turn the mathematical theory into working C code
- Help with debugging and reasoning about algorithms
- Help write this README

Every part of the implementation was **understood, adapted and written by us**, in line with the **42 school rules**.
