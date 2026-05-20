# Wio Terminal Game Console

Arduino CLI project for a Seeed Studio Wio Terminal handheld game console. This repository is trimmed to the final console firmware and the small helper/library files needed to build and upload it.

The console includes a home menu and three playable games:

- Snake
- Blocks
- Sky Raid

## Structure

- `game_console/`: main Wio Terminal sketch and game logic
- `lib/Seeed_Arduino_LIS3DHTR/`: local LIS3DHTR accelerometer library used by Sky Raid
- `tools/bin-to-uf2.mjs`: helper for generating UF2 files for drag-and-drop upload

## Compile

```bash
arduino-cli compile \
  --fqbn Seeeduino:samd:seeed_wio_terminal \
  --library /Users/allen/Library/Arduino15/packages/Seeeduino/hardware/samd/1.8.5/libraries/Seeed_Arduino_LCD \
  --library /Users/allen/Desktop/resourse/Solution/wioTerminal/lib/Seeed_Arduino_LIS3DHTR \
  --export-binaries \
  --output-dir build/game_console \
  game_console
```

The explicit LCD library keeps Arduino CLI from choosing an incompatible local display library.

## Upload

Generate UF2:

```bash
node tools/bin-to-uf2.mjs \
  build/game_console/game_console.ino.bin \
  build/game_console/game_console.ino.uf2
```

Put the Wio Terminal into bootloader mode:

```bash
stty -f /dev/cu.usbmodemXXXX 1200 hupcl
```

Then copy the UF2:

```bash
cp build/game_console/game_console.ino.uf2 /Volumes/Arduino/
```

If the serial path changes, check with:

```bash
ls /dev/cu.usbmodem*
```

## Controls

Home:

- Five-way switch up/down: choose a game
- Five-way switch center: enter selected game

Global:

- Top-middle `WIO_KEY_B`: return home from any game

Snake:

- Five-way switch up/down/left/right: change direction
- Top-right `WIO_KEY_C`: hold to accelerate
- Five-way switch center: restart after game over

Blocks:

- Five-way switch left/right: move piece
- Five-way switch down: soft drop
- Five-way switch center: hard drop or restart after game over
- Top-right `WIO_KEY_C`: rotate

Sky Raid:

- Tilt Wio Terminal: move ship
- Top-right `WIO_KEY_C`: fire
- Five-way switch center: restart after game over

Sky Raid uses the three-button side as forward and the Type-C side as back. It calibrates the current holding angle when entering the game, so hold the Wio Terminal in your neutral playing position before pressing center on the home menu.

## Rendering

The home menu redraws only changed menu rows. Snake, Blocks, and Sky Raid use local cell redraws during gameplay to avoid full-screen flashing.
