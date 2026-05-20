# Wio Terminal Hello World

Arduino CLI examples for Seeed Studio Wio Terminal.

- `hello_world`: prints `Hello World` on the built-in LCD.
- `snake_game`: playable Snake game controlled by the five-way switch. Hold `WIO_KEY_A` to accelerate in the standalone sketch.
- `game_console`: game-console home menu using the selected card UI. It launches Snake, Blocks, and Sky Raid.

## Compile

```bash
arduino-cli compile \
  --fqbn Seeeduino:samd:seeed_wio_terminal \
  --library /Users/allen/Library/Arduino15/packages/Seeeduino/hardware/samd/1.8.5/libraries/Seeed_Arduino_LCD \
  --export-binaries \
  --output-dir build/hello_world \
  hello_world
```

The explicit `--library` flag avoids a local Arduino library conflict where `Seeed_GFX` can be chosen instead of the Wio Terminal LCD library bundled with the Seeed core.

## Upload

If Arduino CLI upload works:

```bash
arduino-cli compile --upload \
  -p /dev/cu.usbmodem11101 \
  --fqbn Seeeduino:samd:seeed_wio_terminal \
  --library /Users/allen/Library/Arduino15/packages/Seeeduino/hardware/samd/1.8.5/libraries/Seeed_Arduino_LCD \
  hello_world
```

If upload fails but the board appears as `/Volumes/Arduino`, use UF2:

```bash
node tools/bin-to-uf2.mjs \
  build/hello_world/hello_world.ino.bin \
  build/hello_world/hello_world.ino.uf2

cp build/hello_world/hello_world.ino.uf2 /Volumes/Arduino/
```

To enter bootloader mode manually, quickly slide the Wio Terminal power/reset switch twice. The blue LED should breathe and the `Arduino` volume should mount.

## Snake Game

Run the logic test:

```bash
c++ -std=c++17 -I. tests/snake_logic_test.cpp -o /tmp/snake_logic_test && /tmp/snake_logic_test
```

Compile:

```bash
arduino-cli compile \
  --fqbn Seeeduino:samd:seeed_wio_terminal \
  --library /Users/allen/Library/Arduino15/packages/Seeeduino/hardware/samd/1.8.5/libraries/Seeed_Arduino_LCD \
  --export-binaries \
  --output-dir build/snake_game \
  snake_game
```

Generate and upload UF2:

```bash
node tools/bin-to-uf2.mjs \
  build/snake_game/snake_game.ino.bin \
  build/snake_game/snake_game.ino.uf2

cp build/snake_game/snake_game.ino.uf2 /Volumes/Arduino/
```

Controls:

- Five-way switch up/down/left/right: change direction
- Top-left button `WIO_KEY_A`: hold to accelerate
- Five-way switch center press: restart after game over

Rendering note: the Snake game uses incremental cell redraws during movement instead of clearing the whole screen each tick. Full-screen redraw is reserved for start, restart, and game over screens. The score sits in a dedicated 20 px top status area, and the playfield starts below it so food and snake cells stay visible.

## Game Console

Run the menu logic test:

```bash
c++ -std=c++17 -I. tests/console_logic_test.cpp -o /tmp/console_logic_test && /tmp/console_logic_test
```

Compile:

```bash
arduino-cli compile \
  --fqbn Seeeduino:samd:seeed_wio_terminal \
  --library /Users/allen/Library/Arduino15/packages/Seeeduino/hardware/samd/1.8.5/libraries/Seeed_Arduino_LCD \
  --library /Users/allen/Desktop/resourse/Solution/wioTerminal/snake_game \
  --library /Users/allen/Desktop/resourse/Solution/wioTerminal/lib/Seeed_Arduino_LIS3DHTR \
  --export-binaries \
  --output-dir build/game_console \
  game_console
```

Generate and upload UF2:

```bash
node tools/bin-to-uf2.mjs \
  build/game_console/game_console.ino.bin \
  build/game_console/game_console.ino.uf2

cp build/game_console/game_console.ino.uf2 /Volumes/Arduino/
```

Home controls:

- Five-way switch up/down: choose a game
- Five-way switch center: enter selected game
- Top-middle button `WIO_KEY_B`: return home from any game

Rendering note: the home menu redraws only the previous and current selected rows when moving up or down. The decorative top-right background block from the browser mockup is omitted on device to avoid an unwanted dark square on the TFT. Blocks and Sky Raid use cached cell colors and redraw only cells whose contents changed during play.

Blocks controls:

- Left/right: move piece
- Down: soft drop
- Center: hard drop or restart after game over
- Top-right `WIO_KEY_C`: rotate
- Top-middle `WIO_KEY_B`: return home

Snake controls in `game_console`:

- Five-way switch up/down/left/right: change direction
- Top-right `WIO_KEY_C`: hold to accelerate
- Top-middle `WIO_KEY_B`: return home
- Five-way switch center press: restart after game over

Sky Raid controls:

- Tilt the Wio Terminal left/right/forward/back: move ship
- Top-right `WIO_KEY_C`: fire
- Center: restart after game over
- Top-middle `WIO_KEY_B`: return home

Sky Raid uses the three-button side as forward and the Type-C side as back. It calibrates the current holding angle when entering the game; hold the Wio Terminal in your neutral playing position before pressing center on the home menu. Tilt movement is stepped: the ship moves at most one grid cell per control tick.
The ship is drawn as a four-cell mound shape: three cells on the bottom row and one centered cell above. Enemy collision is checked against only those occupied ship cells.
Enemies that fly past the bottom edge are removed; only a direct hit on the ship ends the game.
