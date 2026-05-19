#include <TFT_eSPI.h>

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
ConsoleMenu menu;
SnakeGame snake(GridWidth, GridHeight);
BlocksGame blocks;
SkyRaidGame skyRaid;

uint32_t lastTickAt = 0;
uint32_t lastBlocksTickAt = 0;
uint32_t lastSkyRaidTickAt = 0;
uint16_t lastRenderedScore = 0xffff;
GameState lastRenderedState = GameState::GameOver;
bool lastUp = false;
bool lastDown = false;
bool lastLeft = false;
bool lastRight = false;
bool lastPress = false;
bool lastBack = false;

static bool pressed(uint32_t pin) {
  return digitalRead(pin) == LOW;
}

static bool pressedEdge(uint32_t pin, bool& lastState) {
  const bool current = pressed(pin);
  const bool edge = current && !lastState;
  lastState = current;
  return edge;
}

static void resetButtonEdges() {
  lastUp = pressed(WIO_5S_UP);
  lastDown = pressed(WIO_5S_DOWN);
  lastLeft = pressed(WIO_5S_LEFT);
  lastRight = pressed(WIO_5S_RIGHT);
  lastPress = pressed(WIO_5S_PRESS);
  lastBack = pressed(WIO_KEY_C);
}

static void setupButtons() {
  pinMode(WIO_5S_UP, INPUT_PULLUP);
  pinMode(WIO_5S_DOWN, INPUT_PULLUP);
  pinMode(WIO_5S_LEFT, INPUT_PULLUP);
  pinMode(WIO_5S_RIGHT, INPUT_PULLUP);
  pinMode(WIO_5S_PRESS, INPUT_PULLUP);
  pinMode(WIO_KEY_A, INPUT_PULLUP);
  pinMode(WIO_KEY_C, INPUT_PULLUP);
  resetButtonEdges();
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
  tft.print("TOP RIGHT KEY: HOME");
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
  const int16_t cell = 11;
  const int16_t left = 24;
  const int16_t top = 28;
  tft.fillRect(left + x * cell + 1, top + y * cell + 1, cell - 2, cell - 2, color);
}

static void drawBlocksBoard() {
  tft.fillScreen(BackgroundColor);
  tft.setTextColor(TextColor, BackgroundColor);
  tft.setTextSize(2);
  tft.setCursor(156, 30);
  tft.print("Blocks");
  tft.setTextSize(1);
  tft.setCursor(156, 58);
  tft.print("Score ");
  tft.print(blocks.score());
  tft.setCursor(156, 218);
  tft.print("C: HOME");

  tft.drawRect(23, 27, BlocksGame::BoardWidth * 11 + 2, BlocksGame::BoardHeight * 11 + 2, 0x6B4D);
  for (int8_t y = 0; y < BlocksGame::BoardHeight; y += 1) {
    for (int8_t x = 0; x < BlocksGame::BoardWidth; x += 1) {
      if (blocks.hasBoardCell(x, y)) {
        drawBlocksCell(x, y, CardColor);
      } else {
        drawBlocksCell(x, y, 0x0841);
      }
    }
  }

  if (blocks.state() == BlocksState::Playing) {
    const uint16_t color = blockPieceColor(blocks.activeType());
    for (uint8_t i = 0; i < 4; i += 1) {
      const BlockCell cell = blocks.activeCell(i);
      if (cell.y >= 0) {
        drawBlocksCell(cell.x, cell.y, color);
      }
    }
  } else {
    tft.fillRect(142, 92, 160, 62, TFT_BLACK);
    tft.drawRect(142, 92, 160, 62, GameOverColor);
    tft.setTextColor(GameOverColor, TFT_BLACK);
    tft.setTextSize(2);
    tft.setCursor(164, 106);
    tft.print("GAME OVER");
    tft.setTextColor(TextColor, TFT_BLACK);
    tft.setTextSize(1);
    tft.setCursor(166, 132);
    tft.print("CENTER RESTART");
  }
}

static void startBlocks() {
  blocks.reset();
  drawBlocksBoard();
  lastBlocksTickAt = millis();
}

static void drawSkyRaidCell(int8_t x, int8_t y, uint16_t color) {
  const int16_t cell = 12;
  const int16_t left = 64;
  const int16_t top = 20;
  tft.fillRect(left + x * cell + 1, top + y * cell + 1, cell - 2, cell - 2, color);
}

static void drawSkyRaidBoard() {
  tft.fillScreen(BackgroundColor);
  tft.setTextColor(TextColor, BackgroundColor);
  tft.setTextSize(1);
  tft.setCursor(4, 4);
  tft.print("Sky Raid  Score ");
  tft.print(skyRaid.score());
  tft.setCursor(244, 4);
  tft.print("C:HOME");

  tft.drawRect(63, 19, SkyRaidGame::Width * 12 + 2, SkyRaidGame::Height * 12 + 2, 0x6B4D);
  for (int8_t y = 0; y < SkyRaidGame::Height; y += 1) {
    for (int8_t x = 0; x < SkyRaidGame::Width; x += 1) {
      drawSkyRaidCell(x, y, 0x0841);
    }
  }

  if (skyRaid.bulletActive()) {
    drawSkyRaidCell(skyRaid.bulletX(), skyRaid.bulletY(), TFT_YELLOW);
  }
  for (uint8_t i = 0; i < SkyRaidGame::MaxEnemies; i += 1) {
    const Enemy enemy = skyRaid.enemy(i);
    if (enemy.active) {
      drawSkyRaidCell(enemy.x, enemy.y, TFT_RED);
    }
  }
  drawSkyRaidCell(skyRaid.playerX(), SkyRaidGame::PlayerY, TFT_CYAN);

  if (skyRaid.state() == SkyRaidState::GameOver) {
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
}

static void startSkyRaid() {
  skyRaid.reset();
  drawSkyRaidBoard();
  lastSkyRaidTickAt = millis();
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
  tft.setCursor(225, 6);
  tft.print("C: HOME");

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
  if (pressedEdge(WIO_KEY_C, lastBack)) {
    goHome();
  }
}

static void handleBlocks() {
  if (pressedEdge(WIO_KEY_C, lastBack)) {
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
  } else if (pressedEdge(WIO_5S_UP, lastUp)) {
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
  if (pressedEdge(WIO_KEY_C, lastBack)) {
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
  if (pressed(WIO_5S_LEFT)) {
    skyRaid.moveLeft();
    changed = true;
  } else if (pressed(WIO_5S_RIGHT)) {
    skyRaid.moveRight();
    changed = true;
  }
  if (pressedEdge(WIO_5S_PRESS, lastPress) || pressedEdge(WIO_5S_UP, lastUp)) {
    skyRaid.fire();
    changed = true;
  }

  const uint32_t now = millis();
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
  if (pressedEdge(WIO_KEY_C, lastBack)) {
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

  const uint16_t tickMs = pressed(WIO_KEY_A) ? FastTickMs : NormalTickMs;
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
