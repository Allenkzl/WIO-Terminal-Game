#include <TFT_eSPI.h>
#include <Wire.h>
#include "LIS3DHTR.h"

#include "blocks_logic.h"
#include "console_logic.h"
#include "snake_logic.h"
#include "sky_raid_logic.h"

constexpr int8_t GridWidth = 32;
constexpr int8_t GridHeight = 22;
constexpr int16_t CellSize = 10;
constexpr int16_t PlayfieldTop = 20;
constexpr uint16_t NormalTickMs = 180;
constexpr uint16_t FastTickMs = 70;
constexpr uint16_t BlocksTickMs = 480;
constexpr uint16_t SkyRaidTickMs = 150;
constexpr uint16_t SkyRaidTiltTickMs = 180;
constexpr float SkyRaidTiltDeadzone = 0.18f;
constexpr int16_t BlocksCellW = 18;
constexpr int16_t BlocksCellH = 12;
constexpr int16_t BlocksLeft = 8;
constexpr int16_t BlocksTop = 12;
constexpr int16_t BlocksBoardW = BlocksGame::BoardWidth * BlocksCellW;
constexpr int16_t BlocksBoardH = BlocksGame::BoardHeight * BlocksCellH;
constexpr int16_t SkyRaidCell = 12;
constexpr int16_t SkyRaidLeft = 64;
constexpr int16_t SkyRaidTop = 20;
constexpr int16_t SkyRaidBoardW = SkyRaidGame::Width * SkyRaidCell;
constexpr int16_t SkyRaidBoardH = SkyRaidGame::Height * SkyRaidCell;

constexpr uint16_t BackgroundColor = TFT_BLACK;
constexpr uint16_t PanelColor = 0x2104;
constexpr uint16_t CardColor = 0x31A6;
constexpr uint16_t AccentColor = 0xF5EA;
constexpr uint16_t ShadowColor = 0x05E0;
constexpr uint16_t TextColor = TFT_WHITE;
constexpr uint16_t MutedColor = 0xBDF7;
constexpr uint16_t GridColor = 0x18E3;
constexpr uint16_t SnakeHeadColor = TFT_GREEN;
constexpr uint16_t SnakeBodyColor = 0x05E0;
constexpr uint16_t FoodColor = TFT_RED;
constexpr uint16_t GameOverColor = TFT_ORANGE;

TFT_eSPI tft;
LIS3DHTR<TwoWire> accelerometer;
ConsoleMenu menu;
SnakeGame snake(GridWidth, GridHeight);
BlocksGame blocks;
SkyRaidGame skyRaid;

uint32_t lastTickAt = 0;
uint32_t lastBlocksTickAt = 0;
uint32_t lastSkyRaidTickAt = 0;
uint32_t lastSkyRaidTiltAt = 0;
uint16_t lastRenderedScore = 0xffff;
uint16_t lastBlocksRenderedScore = 0xffff;
uint16_t lastSkyRaidRenderedScore = 0xffff;
GameState lastRenderedState = GameState::GameOver;
BlocksState lastBlocksRenderedState = BlocksState::GameOver;
SkyRaidState lastSkyRaidRenderedState = SkyRaidState::GameOver;
uint16_t renderedBlocksCells[BlocksGame::BoardHeight][BlocksGame::BoardWidth];
uint16_t renderedSkyRaidCells[SkyRaidGame::Height][SkyRaidGame::Width];
bool accelerometerReady = false;
float skyRaidCenterX = 0.0f;
float skyRaidCenterY = 0.0f;
bool lastUp = false;
bool lastDown = false;
bool lastLeft = false;
bool lastRight = false;
bool lastPress = false;
bool lastB = false;
bool lastC = false;

static bool pressed(uint32_t pin) {
  return digitalRead(pin) == LOW;
}

static bool pressedEdge(uint32_t pin, bool& lastState) {
  const bool current = pressed(pin);
  const bool edge = current && !lastState;
  lastState = current;
  return edge;
}

static float absFloat(float value) {
  return value < 0.0f ? -value : value;
}

static void resetButtonEdges() {
  lastUp = pressed(WIO_5S_UP);
  lastDown = pressed(WIO_5S_DOWN);
  lastLeft = pressed(WIO_5S_LEFT);
  lastRight = pressed(WIO_5S_RIGHT);
  lastPress = pressed(WIO_5S_PRESS);
  lastB = pressed(WIO_KEY_B);
  lastC = pressed(WIO_KEY_C);
}

static void setupButtons() {
  pinMode(WIO_5S_UP, INPUT_PULLUP);
  pinMode(WIO_5S_DOWN, INPUT_PULLUP);
  pinMode(WIO_5S_LEFT, INPUT_PULLUP);
  pinMode(WIO_5S_RIGHT, INPUT_PULLUP);
  pinMode(WIO_5S_PRESS, INPUT_PULLUP);
  pinMode(WIO_KEY_A, INPUT_PULLUP);
  pinMode(WIO_KEY_B, INPUT_PULLUP);
  pinMode(WIO_KEY_C, INPUT_PULLUP);
  resetButtonEdges();
}

static void setupAccelerometer() {
  accelerometer.begin(Wire1, LIS3DHTR_ADDRESS_UPDATED);
  delay(100);
  if (!accelerometer) {
    accelerometer.begin(Wire1);
    delay(100);
  }

  accelerometerReady = static_cast<bool>(accelerometer);
  if (accelerometerReady) {
    accelerometer.setFullScaleRange(LIS3DHTR_RANGE_2G);
    accelerometer.setOutputDataRate(LIS3DHTR_DATARATE_50HZ);
    accelerometer.setHighSolution(true);
  }
}

static void calibrateSkyRaidTilt() {
  if (!accelerometerReady) {
    return;
  }

  float sumX = 0.0f;
  float sumY = 0.0f;
  constexpr uint8_t Samples = 12;
  for (uint8_t i = 0; i < Samples; i += 1) {
    sumX += accelerometer.getAccelerationX();
    sumY += accelerometer.getAccelerationY();
    delay(4);
  }
  skyRaidCenterX = sumX / Samples;
  skyRaidCenterY = sumY / Samples;
}

static void drawHomeItem(uint8_t index, const char* name, const char* badge, bool selected) {
  const int16_t x = selected ? 23 : 16;
  const int16_t y = 80 + index * 48;
  const int16_t w = 280;
  const int16_t h = 40;

  if (selected) {
    tft.fillRect(x - 7, y + 7, w, h, ShadowColor);
    tft.fillRoundRect(x, y, w, h, 6, AccentColor);
    tft.setTextColor(TFT_BLACK, AccentColor);
  } else {
    tft.fillRoundRect(x, y, w, h, 6, CardColor);
    tft.drawRoundRect(x, y, w, h, 6, 0x6B4D);
    tft.setTextColor(TextColor, CardColor);
  }

  tft.setTextSize(2);
  tft.setCursor(x + 14, y + 12);
  tft.print(name);

  const int16_t badgeX = x + w - 44;
  const uint16_t badgeColor = selected ? TFT_WHITE : AccentColor;
  tft.fillRoundRect(badgeX, y + 9, 32, 22, 4, badgeColor);
  tft.setTextColor(TFT_BLACK, badgeColor);
  tft.setTextSize(1);
  tft.setCursor(badgeX + 9, y + 16);
  tft.print(badge);
}

static const char* homeGameName(uint8_t index) {
  if (index == 1) {
    return "Blocks";
  }
  if (index == 2) {
    return "Sky Raid";
  }
  return "Snake";
}

static const char* homeGameBadge(uint8_t index) {
  if (index == 1) {
    return "02";
  }
  if (index == 2) {
    return "03";
  }
  return "GO";
}

static void clearHomeItem(uint8_t index) {
  const int16_t y = 80 + index * 48;
  tft.fillRect(12, y - 2, 300, 49, PanelColor);
}

static void redrawHomeItem(uint8_t index) {
  clearHomeItem(index);
  drawHomeItem(index, homeGameName(index), homeGameBadge(index), menu.selectedIndex() == index);
}

static void redrawHomeSelection(uint8_t previousIndex) {
  if (previousIndex == menu.selectedIndex()) {
    return;
  }
  redrawHomeItem(previousIndex);
  redrawHomeItem(menu.selectedIndex());
}

static void drawHome() {
  tft.fillScreen(BackgroundColor);
  tft.fillRect(0, 0, 320, 240, PanelColor);

  tft.drawRect(9, 9, 302, 222, 0x632C);

  tft.setTextColor(TextColor, PanelColor);
  tft.setTextSize(3);
  tft.setCursor(16, 16);
  tft.print("PLAY DECK");

  tft.setTextColor(AccentColor, PanelColor);
  tft.setTextSize(1);
  tft.setCursor(18, 48);
  tft.print("WIO TERMINAL HANDHELD");

  redrawHomeItem(0);
  redrawHomeItem(1);
  redrawHomeItem(2);

  tft.setTextColor(MutedColor, PanelColor);
  tft.setTextSize(1);
  tft.setCursor(72, 224);
  tft.print("UP/DOWN SELECT  CENTER ENTER");
}

static void drawComingSoon() {
  tft.fillScreen(PanelColor);
  tft.drawRect(9, 9, 302, 222, 0x632C);

  tft.setTextColor(AccentColor, PanelColor);
  tft.setTextSize(2);
  tft.setCursor(22, 24);
  tft.print(ConsoleMenu::gameName(menu.activeGame()));

  tft.setTextColor(TextColor, PanelColor);
  tft.setTextSize(3);
  tft.setCursor(54, 92);
  tft.print("COMING");
  tft.setCursor(78, 126);
  tft.print("SOON");

  tft.setTextColor(MutedColor, PanelColor);
  tft.setTextSize(1);
  tft.setCursor(86, 218);
  tft.print("TOP MIDDLE KEY: HOME");
}

static uint16_t blockPieceColor(BlockPieceType type) {
  if (type == BlockPieceType::I) {
    return TFT_CYAN;
  }
  if (type == BlockPieceType::O) {
    return TFT_YELLOW;
  }
  if (type == BlockPieceType::T) {
    return TFT_MAGENTA;
  }
  if (type == BlockPieceType::L) {
    return TFT_ORANGE;
  }
  if (type == BlockPieceType::J) {
    return TFT_BLUE;
  }
  if (type == BlockPieceType::S) {
    return TFT_GREEN;
  }
  return TFT_RED;
}

static void drawBlocksCell(int8_t x, int8_t y, uint16_t color) {
  tft.fillRect(BlocksLeft + x * BlocksCellW + 1, BlocksTop + y * BlocksCellH + 1, BlocksCellW - 2, BlocksCellH - 2, color);
}

static uint16_t desiredBlocksCellColor(int8_t x, int8_t y) {
  if (blocks.hasBoardCell(x, y)) {
    return TFT_GREEN;
  }
  if (blocks.state() == BlocksState::Playing && blocks.isActiveCell(x, y)) {
    return blockPieceColor(blocks.activeType());
  }
  return 0x0841;
}

static void invalidateBlocksCells() {
  for (int8_t y = 0; y < BlocksGame::BoardHeight; y += 1) {
    for (int8_t x = 0; x < BlocksGame::BoardWidth; x += 1) {
      renderedBlocksCells[y][x] = 0xffff;
    }
  }
}

static void drawBlocksStatus() {
  if (blocks.score() == lastBlocksRenderedScore) {
    return;
  }
  tft.fillRect(204, 48, 104, 16, BackgroundColor);
  tft.setTextColor(TextColor, BackgroundColor);
  tft.setTextSize(1);
  tft.setCursor(204, 52);
  tft.print("Score ");
  tft.print(blocks.score());
  lastBlocksRenderedScore = blocks.score();
}

static void drawBlocksFrame() {
  tft.fillScreen(BackgroundColor);
  tft.drawRect(BlocksLeft - 1, BlocksTop - 1, BlocksBoardW + 2, BlocksBoardH + 2, 0x6B4D);

  tft.setTextColor(TextColor, BackgroundColor);
  tft.setTextSize(2);
  tft.setCursor(204, 18);
  tft.print("Blocks");
  tft.setTextSize(1);
  tft.setCursor(204, 84);
  tft.print("LEFT/RIGHT");
  tft.setCursor(204, 104);
  tft.print("DOWN DROP");
  tft.setCursor(204, 124);
  tft.print("CENTER HARD");
  tft.setCursor(204, 144);
  tft.print("C ROTATE");
  tft.setCursor(204, 218);
  tft.print("B HOME");
}

static void drawBlocksBoard() {
  drawBlocksStatus();

  for (int8_t y = 0; y < BlocksGame::BoardHeight; y += 1) {
    for (int8_t x = 0; x < BlocksGame::BoardWidth; x += 1) {
      const uint16_t color = desiredBlocksCellColor(x, y);
      if (renderedBlocksCells[y][x] != color) {
        drawBlocksCell(x, y, color);
        renderedBlocksCells[y][x] = color;
      }
    }
  }

  if (blocks.state() == BlocksState::Playing) {
    if (lastBlocksRenderedState != BlocksState::Playing) {
      tft.fillRect(202, 92, 110, 78, BackgroundColor);
    }
  } else {
    if (lastBlocksRenderedState != BlocksState::GameOver) {
      tft.fillRect(202, 92, 110, 78, TFT_BLACK);
      tft.drawRect(202, 92, 110, 78, GameOverColor);
      tft.setTextColor(GameOverColor, TFT_BLACK);
      tft.setTextSize(1);
      tft.setCursor(218, 110);
      tft.print("GAME");
      tft.setCursor(218, 124);
      tft.print("OVER");
      tft.setTextColor(TextColor, TFT_BLACK);
      tft.setTextSize(1);
      tft.setCursor(210, 148);
      tft.print("CENTER");
    }
  }
  lastBlocksRenderedState = blocks.state();
}

static void startBlocks() {
  blocks.reset();
  lastBlocksRenderedScore = 0xffff;
  lastBlocksRenderedState = BlocksState::GameOver;
  invalidateBlocksCells();
  drawBlocksFrame();
  drawBlocksBoard();
  lastBlocksTickAt = millis();
}

static void drawSkyRaidCell(int8_t x, int8_t y, uint16_t color) {
  if (x < 0 || x >= SkyRaidGame::Width || y < 0 || y >= SkyRaidGame::Height) {
    return;
  }
  tft.fillRect(SkyRaidLeft + x * SkyRaidCell + 1, SkyRaidTop + y * SkyRaidCell + 1, SkyRaidCell - 2, SkyRaidCell - 2, color);
}

static void drawSkyRaidShip(int8_t x, int8_t y, uint16_t color) {
  drawSkyRaidCell(x - 1, y, color);
  drawSkyRaidCell(x, y, color);
  drawSkyRaidCell(x + 1, y, color);
  drawSkyRaidCell(x, y - 1, color);
}

static bool isSkyRaidShipCell(int8_t x, int8_t y) {
  return (x == skyRaid.playerX() && y == skyRaid.playerY() - 1) ||
         (y == skyRaid.playerY() && x >= skyRaid.playerX() - 1 && x <= skyRaid.playerX() + 1);
}

static uint16_t desiredSkyRaidCellColor(int8_t x, int8_t y) {
  if (isSkyRaidShipCell(x, y)) {
    return TFT_CYAN;
  }
  if (skyRaid.bulletActive() && skyRaid.bulletX() == x && skyRaid.bulletY() == y) {
    return TFT_YELLOW;
  }
  for (uint8_t i = 0; i < SkyRaidGame::MaxEnemies; i += 1) {
    const Enemy enemy = skyRaid.enemy(i);
    if (enemy.active && enemy.x == x && enemy.y == y) {
      return TFT_RED;
    }
  }
  return 0x0841;
}

static void invalidateSkyRaidCells() {
  for (int8_t y = 0; y < SkyRaidGame::Height; y += 1) {
    for (int8_t x = 0; x < SkyRaidGame::Width; x += 1) {
      renderedSkyRaidCells[y][x] = 0xffff;
    }
  }
}

static void drawSkyRaidStatus() {
  if (skyRaid.score() == lastSkyRaidRenderedScore) {
    return;
  }
  tft.fillRect(4, 0, 180, 18, BackgroundColor);
  tft.setTextColor(TextColor, BackgroundColor);
  tft.setTextSize(1);
  tft.setCursor(4, 4);
  tft.print("Sky Raid  Score ");
  tft.print(skyRaid.score());
  lastSkyRaidRenderedScore = skyRaid.score();
}

static void drawSkyRaidFrame() {
  tft.fillScreen(BackgroundColor);
  drawSkyRaidStatus();
  tft.setTextColor(TextColor, BackgroundColor);
  tft.setTextSize(1);
  tft.setCursor(204, 4);
  tft.print(accelerometerReady ? "TILT" : "KEYS");
  tft.setCursor(244, 4);
  tft.print("C:FIRE");
  tft.setCursor(292, 4);
  tft.print("B");
  tft.drawRect(SkyRaidLeft - 1, SkyRaidTop - 1, SkyRaidBoardW + 2, SkyRaidBoardH + 2, 0x6B4D);
}

static void drawSkyRaidBoard() {
  drawSkyRaidStatus();

  for (int8_t y = 0; y < SkyRaidGame::Height; y += 1) {
    for (int8_t x = 0; x < SkyRaidGame::Width; x += 1) {
      const uint16_t color = desiredSkyRaidCellColor(x, y);
      if (renderedSkyRaidCells[y][x] != color) {
        drawSkyRaidCell(x, y, color);
        renderedSkyRaidCells[y][x] = color;
      }
    }
  }

  if (skyRaid.state() == SkyRaidState::GameOver && lastSkyRaidRenderedState != SkyRaidState::GameOver) {
    tft.fillRect(72, 88, 176, 72, TFT_BLACK);
    tft.drawRect(72, 88, 176, 72, GameOverColor);
    tft.setTextColor(GameOverColor, TFT_BLACK);
    tft.setTextSize(2);
    tft.setCursor(96, 104);
    tft.print("GAME OVER");
    tft.setTextColor(TextColor, TFT_BLACK);
    tft.setTextSize(1);
    tft.setCursor(104, 132);
    tft.print("CENTER RESTART");
  }
  lastSkyRaidRenderedState = skyRaid.state();
}

static void startSkyRaid() {
  skyRaid.reset();
  calibrateSkyRaidTilt();
  lastSkyRaidRenderedScore = 0xffff;
  lastSkyRaidRenderedState = SkyRaidState::GameOver;
  invalidateSkyRaidCells();
  drawSkyRaidFrame();
  drawSkyRaidBoard();
  lastSkyRaidTickAt = millis();
  lastSkyRaidTiltAt = millis();
}

static void readSnakeDirection() {
  if (pressed(WIO_5S_UP)) {
    snake.setDirection(Direction::Up);
  } else if (pressed(WIO_5S_DOWN)) {
    snake.setDirection(Direction::Down);
  } else if (pressed(WIO_5S_LEFT)) {
    snake.setDirection(Direction::Left);
  } else if (pressed(WIO_5S_RIGHT)) {
    snake.setDirection(Direction::Right);
  }
}

static void drawSnakeCell(Cell cell, uint16_t color) {
  const int16_t x = cell.x * CellSize;
  const int16_t y = PlayfieldTop + cell.y * CellSize;
  tft.fillRect(x + 1, y + 1, CellSize - 2, CellSize - 2, color);
}

static void clearSnakeCell(Cell cell) {
  drawSnakeCell(cell, BackgroundColor);
}

static void drawSnakeScore() {
  if (snake.score() == lastRenderedScore && snake.state() == lastRenderedState) {
    return;
  }

  tft.fillRect(0, 0, 320, PlayfieldTop, BackgroundColor);
  tft.setTextColor(TextColor, BackgroundColor);
  tft.setTextSize(2);
  tft.setCursor(4, 2);
  tft.print("Score ");
  tft.print(snake.score());
  tft.setTextSize(1);
  tft.setCursor(188, 6);
  tft.print("C: FAST  B: HOME");

  lastRenderedScore = snake.score();
  lastRenderedState = snake.state();
}

static void drawSnakeBoard() {
  tft.fillScreen(BackgroundColor);

  for (int16_t x = 0; x < GridWidth * CellSize; x += CellSize) {
    tft.drawFastVLine(x, PlayfieldTop, GridHeight * CellSize, GridColor);
  }
  for (int16_t y = 0; y < GridHeight * CellSize; y += CellSize) {
    tft.drawFastHLine(0, PlayfieldTop + y, GridWidth * CellSize, GridColor);
  }

  drawSnakeCell(snake.food(), FoodColor);
  for (uint16_t i = 0; i < snake.length(); i += 1) {
    drawSnakeCell(snake.segment(i), i == 0 ? SnakeHeadColor : SnakeBodyColor);
  }

  drawSnakeScore();

  if (snake.state() == GameState::GameOver) {
    tft.fillRect(48, 92, 224, 76, TFT_BLACK);
    tft.drawRect(48, 92, 224, 76, GameOverColor);
    tft.setTextColor(GameOverColor, TFT_BLACK);
    tft.setTextSize(3);
    tft.setCursor(76, 106);
    tft.print("GAME OVER");
    tft.setTextColor(TextColor, TFT_BLACK);
    tft.setTextSize(2);
    tft.setCursor(74, 140);
    tft.print("Press center");
  }
}

static void drawSnakeStep(Cell previousHead) {
  if (!snake.ateFoodLastStep()) {
    clearSnakeCell(snake.lastTail());
  }

  drawSnakeCell(previousHead, SnakeBodyColor);
  drawSnakeCell(snake.head(), SnakeHeadColor);

  if (snake.ateFoodLastStep()) {
    drawSnakeCell(snake.food(), FoodColor);
    drawSnakeScore();
  }

  if (snake.state() == GameState::GameOver) {
    drawSnakeBoard();
  }
}

static void startSnake() {
  snake.reset();
  lastRenderedScore = 0xffff;
  lastRenderedState = GameState::GameOver;
  drawSnakeBoard();
  lastTickAt = millis();
}

static void goHome() {
  menu.goHome();
  resetButtonEdges();
  drawHome();
}

static void enterSelected() {
  menu.enterSelected();
  resetButtonEdges();
  if (menu.screen() == ConsoleScreen::Snake) {
    startSnake();
  } else if (menu.screen() == ConsoleScreen::Blocks) {
    startBlocks();
  } else if (menu.screen() == ConsoleScreen::SkyRaid) {
    startSkyRaid();
  } else {
    drawComingSoon();
  }
}

static void handleHome() {
  if (pressedEdge(WIO_5S_UP, lastUp)) {
    const uint8_t previousIndex = menu.selectedIndex();
    menu.moveUp();
    redrawHomeSelection(previousIndex);
  } else if (pressedEdge(WIO_5S_DOWN, lastDown)) {
    const uint8_t previousIndex = menu.selectedIndex();
    menu.moveDown();
    redrawHomeSelection(previousIndex);
  } else if (pressedEdge(WIO_5S_PRESS, lastPress)) {
    enterSelected();
  }
}

static void handleComingSoon() {
  if (pressedEdge(WIO_KEY_B, lastB)) {
    goHome();
  }
}

static void handleBlocks() {
  if (pressedEdge(WIO_KEY_B, lastB)) {
    goHome();
    return;
  }

  if (blocks.state() == BlocksState::GameOver) {
    if (pressedEdge(WIO_5S_PRESS, lastPress)) {
      startBlocks();
    }
    return;
  }

  bool changed = false;
  if (pressedEdge(WIO_5S_LEFT, lastLeft)) {
    blocks.moveLeft();
    changed = true;
  } else if (pressedEdge(WIO_5S_RIGHT, lastRight)) {
    blocks.moveRight();
    changed = true;
  } else if (pressedEdge(WIO_KEY_C, lastC)) {
    blocks.rotate();
    changed = true;
  } else if (pressedEdge(WIO_5S_DOWN, lastDown)) {
    blocks.softDrop();
    changed = true;
  } else if (pressedEdge(WIO_5S_PRESS, lastPress)) {
    blocks.hardDrop();
    changed = true;
  }

  const uint32_t now = millis();
  if (now - lastBlocksTickAt >= BlocksTickMs) {
    blocks.softDrop();
    changed = true;
    lastBlocksTickAt = now;
  }

  if (changed) {
    drawBlocksBoard();
  }
}

static void handleSkyRaid() {
  if (pressedEdge(WIO_KEY_B, lastB)) {
    goHome();
    return;
  }

  if (skyRaid.state() == SkyRaidState::GameOver) {
    if (pressedEdge(WIO_5S_PRESS, lastPress)) {
      startSkyRaid();
    }
    return;
  }

  bool changed = false;
  const uint32_t now = millis();
  if (accelerometerReady && now - lastSkyRaidTiltAt >= SkyRaidTiltTickMs) {
    const float x = accelerometer.getAccelerationX() - skyRaidCenterX;
    const float y = accelerometer.getAccelerationY() - skyRaidCenterY;
    const float absX = absFloat(x);
    const float absY = absFloat(y);

    if (absX >= absY && absX > SkyRaidTiltDeadzone) {
      if (x > 0.0f) {
        skyRaid.moveDown();
      } else {
        skyRaid.moveUp();
      }
      changed = true;
    } else if (absY > SkyRaidTiltDeadzone) {
      if (y > 0.0f) {
        skyRaid.moveLeft();
      } else {
        skyRaid.moveRight();
      }
      changed = true;
    }

    lastSkyRaidTiltAt = now;
  } else if (!accelerometerReady && now - lastSkyRaidTiltAt >= SkyRaidTiltTickMs) {
    if (pressed(WIO_5S_LEFT)) {
      skyRaid.moveLeft();
      changed = true;
    } else if (pressed(WIO_5S_RIGHT)) {
      skyRaid.moveRight();
      changed = true;
    } else if (pressed(WIO_5S_UP)) {
      skyRaid.moveUp();
      changed = true;
    } else if (pressed(WIO_5S_DOWN)) {
      skyRaid.moveDown();
      changed = true;
    }
    lastSkyRaidTiltAt = now;
  }
  if (pressedEdge(WIO_KEY_C, lastC)) {
    skyRaid.fire();
    changed = true;
  }

  if (now - lastSkyRaidTickAt >= SkyRaidTickMs) {
    skyRaid.step();
    changed = true;
    lastSkyRaidTickAt = now;
  }

  if (changed) {
    drawSkyRaidBoard();
  }
}

static void handleSnake() {
  if (pressedEdge(WIO_KEY_B, lastB)) {
    goHome();
    return;
  }

  if (snake.state() == GameState::GameOver) {
    if (pressedEdge(WIO_5S_PRESS, lastPress)) {
      startSnake();
    }
    return;
  }

  readSnakeDirection();

  const uint16_t tickMs = pressed(WIO_KEY_C) ? FastTickMs : NormalTickMs;
  const uint32_t now = millis();
  if (now - lastTickAt >= tickMs) {
    const Cell previousHead = snake.head();
    snake.step();
    drawSnakeStep(previousHead);
    lastTickAt = now;
  }
}

void setup() {
  Serial.begin(115200);
  setupButtons();
  setupAccelerometer();

  tft.begin();
  tft.setRotation(3);
  drawHome();

  Serial.println("Game console started");
}

void loop() {
  if (menu.screen() == ConsoleScreen::Home) {
    handleHome();
  } else if (menu.screen() == ConsoleScreen::Snake) {
    handleSnake();
  } else if (menu.screen() == ConsoleScreen::Blocks) {
    handleBlocks();
  } else if (menu.screen() == ConsoleScreen::SkyRaid) {
    handleSkyRaid();
  } else {
    handleComingSoon();
  }
}
