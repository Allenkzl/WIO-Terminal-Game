# Wio Terminal Hello World Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build and upload a minimal Arduino sketch that prints `Hello World` on the Wio Terminal LCD.

**Architecture:** Use a single Arduino sketch under `hello_world/`. The sketch initializes serial output for diagnostics and the Wio Terminal LCD through `TFT_eSPI`, clears the screen, and prints fixed text. Upload is handled by Arduino CLI with Seeed's SAMD board package.

**Tech Stack:** Arduino CLI, Seeed Arduino SAMD core, `TFT_eSPI`, Wio Terminal.

---

### Task 1: Project Skeleton

**Files:**
- Create: `AGENTS.md`
- Create: `docs/superpowers/plans/2026-05-19-wio-terminal-hello-world.md`
- Create: `hello_world/hello_world.ino`

- [ ] **Step 1: Create project metadata**

Create `AGENTS.md` with project context, active branch, conventions, and changelog.

- [ ] **Step 2: Create the Arduino sketch**

Create `hello_world/hello_world.ino`:

```cpp
#include <TFT_eSPI.h>

TFT_eSPI tft;

void setup() {
  Serial.begin(115200);

  tft.begin();
  tft.setRotation(3);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(3);
  tft.setCursor(40, 90);
  tft.println("Hello World");

  Serial.println("Hello World displayed on Wio Terminal");
}

void loop() {
}
```

- [ ] **Step 3: Configure Arduino CLI**

Run:

```bash
arduino-cli config add board_manager.additional_urls https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json
arduino-cli core update-index
arduino-cli core install Seeeduino:samd
```

Expected: `Seeeduino:samd` appears in `arduino-cli core list`.

- [ ] **Step 4: Compile**

Run:

```bash
arduino-cli compile --fqbn Seeeduino:samd:seeed_wio_terminal hello_world
```

Expected: compile succeeds.

If Arduino CLI selects the user-level `Seeed_GFX` library and fails with missing `TFT_SCLK` or `TFT_MOSI`, run:

```bash
arduino-cli compile --fqbn Seeeduino:samd:seeed_wio_terminal --library /Users/allen/Library/Arduino15/packages/Seeeduino/hardware/samd/1.8.5/libraries/Seeed_Arduino_LCD hello_world
```

Expected: compile succeeds and reports `Used library Seeed_Arduino_LCD`.

- [ ] **Step 5: Upload**

Run after Wio Terminal appears as `/dev/cu.usbmodem...`:

```bash
arduino-cli compile --upload -p /dev/cu.usbmodemXXXX --fqbn Seeeduino:samd:seeed_wio_terminal --library /Users/allen/Library/Arduino15/packages/Seeeduino/hardware/samd/1.8.5/libraries/Seeed_Arduino_LCD hello_world
```

Expected: upload succeeds and the Wio Terminal LCD displays `Hello World`.

- [ ] **Step 6: Commit**

Run:

```bash
git add AGENTS.md docs/superpowers/plans/2026-05-19-wio-terminal-hello-world.md hello_world/hello_world.ino
git commit -m "feat: add Wio Terminal hello world"
```

Expected: commit succeeds on `feature/hello-world`.

### Self-Review

- Spec coverage: The plan covers project structure, sketch creation, Arduino CLI setup, compile, library conflict handling, upload, and commit.
- Placeholder scan: No placeholders remain. The upload port uses `XXXX` only because the real serial path must be detected from the connected device.
- Type consistency: File paths and FQBN are consistent across all tasks.
