# Wio Terminal Snake Game Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Add a playable Snake game sketch for Wio Terminal controlled by the five-way switch, with `WIO_KEY_A` hold-to-accelerate.

**Architecture:** Put pure game rules in `snake_game/snake_logic.h` and verify them with a local C++ test. Put LCD rendering, Wio Terminal input pins, timing, and restart handling in `snake_game/snake_game.ino`. Reuse the existing Arduino CLI compile and UF2 upload workflow.

**Tech Stack:** Arduino CLI, Seeed Wio Terminal SAMD core, `TFT_eSPI`, native C++ logic test.

---

### Task 1: Native Logic Test

**Files:**
- Create: `tests/snake_logic_test.cpp`
- Create: `snake_game/snake_logic.h`

- [ ] **Step 1: Write failing logic tests**

Create `tests/snake_logic_test.cpp` to include `snake_game/snake_logic.h` and assert initial state, movement, reverse prevention, food growth, wall collision, and restart.

- [ ] **Step 2: Run test and confirm RED**

Run:

```bash
c++ -std=c++17 -I. tests/snake_logic_test.cpp -o /tmp/snake_logic_test && /tmp/snake_logic_test
```

Expected: fail because `snake_game/snake_logic.h` does not exist yet.

- [ ] **Step 3: Implement game logic**

Create `snake_game/snake_logic.h` with a fixed-capacity snake, deterministic food placement, direction handling, collision detection, score, and reset support.

- [ ] **Step 4: Run test and confirm GREEN**

Run:

```bash
c++ -std=c++17 -I. tests/snake_logic_test.cpp -o /tmp/snake_logic_test && /tmp/snake_logic_test
```

Expected: test prints `snake logic tests passed`.

### Task 2: Arduino Game Sketch

**Files:**
- Create: `snake_game/snake_game.ino`
- Modify: `README.md`
- Modify: `AGENTS.md`

- [ ] **Step 1: Write Arduino sketch**

Create `snake_game/snake_game.ino` that initializes the LCD, sets input pins to `INPUT_PULLUP`, reads the five-way switch and `WIO_KEY_A`, updates the logic at normal or accelerated tick intervals, renders the board, and restarts on `WIO_5S_PRESS` after game over.

- [ ] **Step 2: Compile**

Run:

```bash
arduino-cli compile --fqbn Seeeduino:samd:seeed_wio_terminal --library /Users/allen/Library/Arduino15/packages/Seeeduino/hardware/samd/1.8.5/libraries/Seeed_Arduino_LCD --export-binaries --output-dir build/snake_game snake_game
```

Expected: compile succeeds.

- [ ] **Step 3: Generate UF2**

Run:

```bash
node tools/bin-to-uf2.mjs build/snake_game/snake_game.ino.bin build/snake_game/snake_game.ino.uf2
```

Expected: UF2 file is generated.

- [ ] **Step 4: Upload**

When `/Volumes/Arduino` is mounted:

```bash
cp build/snake_game/snake_game.ino.uf2 /Volumes/Arduino/
```

Expected: volume unmounts and Wio Terminal restarts into the Snake game.

- [ ] **Step 5: Commit**

Run:

```bash
git add AGENTS.md README.md docs/superpowers/specs/2026-05-19-snake-game-design.md docs/superpowers/plans/2026-05-19-snake-game.md snake_game tests
git commit -m "feat: add Wio Terminal snake game"
```

Expected: commit succeeds on `feature/snake-game`.

### Self-Review

- Spec coverage: The plan covers standalone sketch, five-way switch movement, `WIO_KEY_A` acceleration, game-over restart, native logic tests, Arduino compile, UF2 generation, and upload.
- Placeholder scan: No placeholders remain.
- Type consistency: File names, commands, and sketch names are consistent.
