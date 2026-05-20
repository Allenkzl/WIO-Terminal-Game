# Wio Terminal Snake Game Design

## Goal

Build a standalone `snake_game` Arduino sketch for Wio Terminal. The game runs on the built-in LCD, uses the five-way switch for direction, and uses the top-left button `WIO_KEY_A` as a hold-to-accelerate control.

## Approach

Keep the existing `hello_world` sketch unchanged. Add `snake_game/snake_logic.h` for pure game-state rules and `snake_game/snake_game.ino` for hardware integration, rendering, input, timing, and upload. This keeps the Arduino-facing code small and lets the core rules be checked with a local C++ test before flashing.

## Gameplay

- Display uses landscape rotation.
- The screen is a 32 x 24 grid with 10 px cells.
- Snake starts near the center and moves right.
- Five-way switch controls up, down, left, and right.
- Immediate reverse direction is ignored.
- `WIO_KEY_A` is hold-to-speed-up.
- Eating food grows the snake and increases score.
- Hitting a wall or the snake body ends the game.
- After game over, pressing the five-way switch center button restarts.

## Rendering

Draw a simple dark playfield, green snake cells, red food cell, and a compact score label. Redraw the full board each tick to keep implementation simple and reliable.

## Verification

- Run a native C++ logic test for movement, reverse prevention, growth, wall collision, and restart state.
- Compile the Arduino sketch with the Seeed core LCD library explicitly selected.
- Generate a UF2 file and copy it to the Wio Terminal bootloader volume for upload.

## Decisions

- Use a standalone sketch rather than replacing `hello_world`.
- Use `WIO_KEY_A` as the top-left acceleration button.
- Use UF2 upload as the dependable path because Arduino CLI serial upload had bootloader port switching trouble on this device.
