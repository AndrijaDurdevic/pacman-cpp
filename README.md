# Pac-Man (C++ / SFML)

A Pac-Man clone written in C++17 with [SFML 2.5](https://www.sfml-dev.org/), made as the final homework
for the *Object-Oriented Programming* course at the Faculty of Science, University of Zagreb (2023).

<!-- TODO: add a screenshot or GIF of gameplay here -->

## Features

- Four ghosts, each with its own targeting behaviour (direct chase, a pincer target computed from the red
  ghost's position, …)
- Power pellets: ghosts turn frightened and blink before recovering; eaten ghosts return to the ghost house
- Tunnel wrap-around on both sides of the map
- Score, 3 lives, *try again* / *game over* / *victory* screens
- Every cleared level makes the game faster and shortens the frightened time

## Controls

| Key | Action |
|---|---|
| Arrow keys | Move |
| Enter | Start / continue |

## Building

Requires CMake ≥ 3.16, a C++17 compiler and SFML 2.5.

```sh
cmake -S . -B build
cmake --build build
cd build && ./pacman
```

On Windows, point CMake at your SFML install, e.g. `cmake -S . -B build -DSFML_DIR=C:/SFML-2.5.1/lib/cmake/SFML`,
and copy the SFML DLLs next to the executable.

### Font (not included)

The score, lives and title screens use the *Invasion2000* font by Jakob Fischer (pizzadude.dk). The font
file states that it may not be distributed without the author's permission, so it is **not included**.
Download it from the author and place `INVASION2000.TTF` in the project folder before running CMake;
without it the game runs but no text is shown.

## Code overview

Identifiers and comments are in Croatian.

| File | Contents |
|---|---|
| `main.cpp` | Game loop, levels, lives, screens |
| `Pacman.*` | Pac-Man movement, wall collision, eating pellets |
| `Ghost.*` | Ghost movement and per-ghost AI (`update1`–`update4`), frightened / eaten states |
| `GhostManager.*` | Owns the four ghosts, frightened mode, ghost–Pac-Man collisions |
| `PomocneFunkcije.*` | Map parsing and drawing, text screens |
| `DetekcijaKolizije.*` | Collision helpers |

## Credits and licence

The map-sketch format, map parsing and wall-tile drawing, the ghost colours and the sprite sheets
(`*16.png`) are adapted from [Kofybrek/Pacman](https://github.com/Kofybrek/Pacman), which is licensed under
GPL-3.0. The movement, ghost AI, collision handling, scoring, lives and levels are my own.

Because it builds on GPL-3.0 code and assets, this project is also released under the
[GNU General Public License v3.0](LICENSE).
