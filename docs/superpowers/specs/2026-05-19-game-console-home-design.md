# Wio Terminal Game Console Home Design

## Goal

Turn the Wio Terminal sketch into a small game-console launcher. The home screen uses UI option B from the browser mockups, lets the user choose a game with the five-way switch, enters with the center button, and returns home from a game with the top-right button `WIO_KEY_C`.

## Scope

- Add a new standalone `game_console` sketch.
- Keep `snake_game` as a standalone development sketch.
- Implement Snake as the first playable game inside `game_console`.
- Add two placeholder entries: Blocks and Sky Raid. Entering either shows `COMING SOON`.
- Do not implement Tetris or plane shooter logic yet.

## Interaction

- Home:
  - `WIO_5S_UP`: move selection up.
  - `WIO_5S_DOWN`: move selection down.
  - `WIO_5S_PRESS`: enter selected item.
- Snake:
  - Five-way switch controls direction.
  - `WIO_KEY_A`: hold to accelerate.
  - `WIO_KEY_C`: return to home.
  - On Game Over, five-way center restarts Snake.
- Coming Soon:
  - `WIO_KEY_C`: return to home.

## UI

Use option B: a modern game-card style with title `PLAY DECK`, subtitle `WIO TERMINAL HANDHELD`, three stacked menu items, and a highlighted selected row. Use English labels (`Snake`, `Blocks`, `Sky Raid`) because the built-in TFT font is ASCII-friendly.

## Verification

- Native C++ tests cover menu navigation, enter selection, and back-to-home state transitions.
- Existing Snake logic tests continue to pass.
- Arduino CLI compile succeeds for `game_console`.
- Generate UF2 and upload through `/Volumes/Arduino`.
