# Wio Terminal Hello World

Minimal Arduino CLI example for Seeed Studio Wio Terminal. The sketch prints `Hello World` on the built-in LCD.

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
