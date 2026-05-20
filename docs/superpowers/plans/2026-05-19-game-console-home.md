# Wio Terminal Game Console Home Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Add a game-console home screen that launches Snake and placeholder Coming Soon pages for two future games.

**Architecture:** Add pure menu state logic in `game_console/console_logic.h` with a native test. Add `game_console/game_console.ino` for Wio Terminal rendering, input handling, Snake integration, Coming Soon screens, and back-to-home behavior. Reuse `snake_game/snake_logic.h` for Snake rules.

**Tech Stack:** Arduino CLI, Seeed Wio Terminal SAMD core, `TFT_eSPI`, native C++ tests.

---

### Task 1: Menu Logic

**Files:**
- Create: `tests/console_logic_test.cpp`
- Create: `game_console/console_logic.h`

- [ ] **Step 1: Write failing menu tests**

Create tests that assert initial home selection, up/down wrap-around, entering selected games, and returning home.

- [ ] **Step 2: Run RED**

Run:

```bash
c++ -std=c++17 -I. tests/console_logic_test.cpp -o /tmp/console_logic_test && /tmp/console_logic_test
```

Expected: fail because `game_console/console_logic.h` does not exist yet.

- [ ] **Step 3: Implement menu logic**

Create `game_console/console_logic.h` with `ConsoleMenu`, `ConsoleScreen`, and selection helpers.

- [ ] **Step 4: Run GREEN**

Run:

```bash
c++ -std=c++17 -I. tests/console_logic_test.cpp -o /tmp/console_logic_test && /tmp/console_logic_test
```

Expected: test prints `console logic tests passed`.

### Task 2: Game Console Sketch

**Files:**
- Create: `game_console/game_console.ino`
- Modify: `README.md`
- Modify: `AGENTS.md`

- [ ] **Step 1: Build the Wio Terminal sketch**

Create `game_console/game_console.ino` with option-B home UI, menu input, Snake integration, Coming Soon screens, and top-right back behavior.

- [ ] **Step 2: Verify all native tests**

Run:

```bash
c++ -std=c++17 -I. tests/snake_logic_test.cpp -o /tmp/snake_logic_test && /tmp/snake_logic_test
c++ -std=c++17 -I. tests/console_logic_test.cpp -o /tmp/console_logic_test && /tmp/console_logic_test
```

Expected: both tests pass.

- [ ] **Step 3: Compile game console**

Run:

```bash
arduino-cli compile --fqbn Seeeduino:samd:seeed_wio_terminal --library /Users/allen/Library/Arduino15/packages/Seeeduino/hardware/samd/1.8.5/libraries/Seeed_Arduino_LCD --library /Users/allen/Desktop/resourse/Solution/wioTerminal/snake_game --export-binaries --output-dir build/game_console game_console
```

Expected: compile succeeds.

- [ ] **Step 4: Generate and upload UF2**

Run:

```bash
node tools/bin-to-uf2.mjs build/game_console/game_console.ino.bin build/game_console/game_console.ino.uf2
cp build/game_console/game_console.ino.uf2 /Volumes/Arduino/
```

Expected: Wio Terminal restarts into the home menu.

- [ ] **Step 5: Commit**

Run:

```bash
git add AGENTS.md README.md docs/ui-mockups docs/superpowers/specs/2026-05-19-game-console-home-design.md docs/superpowers/plans/2026-05-19-game-console-home.md game_console tests/console_logic_test.cpp
git commit -m "feat: add game console home menu"
```

Expected: commit succeeds on `feature/game-console-home`.

### Self-Review

- Spec coverage: The plan covers option-B home UI, Snake launch, Coming Soon placeholders, top-right back key, tests, compile, UF2 upload, and docs.
- Placeholder scan: No placeholders remain.
- Type consistency: File names, commands, and sketch names are consistent.
