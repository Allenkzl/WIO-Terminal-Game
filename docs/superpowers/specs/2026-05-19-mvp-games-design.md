# Wio Terminal MVP Games Design

## Goal

Replace the Coming Soon placeholders with playable MVP versions of Blocks and Sky Raid in the Wio Terminal game console.

## Scope

- Keep the existing home menu and Snake game.
- Add a playable Blocks game inspired by classic falling blocks.
- Add a playable Sky Raid shooter.
- Keep both games compact, deterministic, and suitable for the Wio Terminal controls.
- `WIO_KEY_C` returns to the home menu from every game.

## Blocks MVP

- Board: 10 x 18.
- Pieces: the seven classic tetromino shapes.
- Controls:
  - Left/right: move piece.
  - Down: soft drop.
  - Up: rotate clockwise.
  - Center: hard drop.
  - Top-right `WIO_KEY_C`: home.
- Game loop drops the active piece on a timer.
- Full rows are cleared, score increases by cleared rows, and game ends if a new piece cannot spawn.

## Sky Raid MVP

- Player ship sits near the bottom and moves left/right.
- Center or up fires one bullet when no active player bullet is present.
- Enemies spawn at the top and move downward on a timer.
- Bullet hitting enemy increases score.
- Enemy touching the player or reaching the bottom ends the game.
- Top-right `WIO_KEY_C` returns home.

## Rendering

Use simple rectangular cells and low redraw complexity. Full board redraw per tick is acceptable for Blocks and Sky Raid MVP because their update areas are smaller than the full home screen and the immediate goal is playable correctness. Avoid decorative elements that previously caused TFT artifacts.

## Verification

- Native C++ tests cover Blocks movement, rotation, hard drop, row clearing, and game over.
- Native C++ tests cover Sky Raid movement, firing, enemy hit scoring, and collision game over.
- Existing Snake and console tests continue to pass.
- Arduino CLI compiles `game_console`.
- UF2 is generated and uploaded to the Wio Terminal.
