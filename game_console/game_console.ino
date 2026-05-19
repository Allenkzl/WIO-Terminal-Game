#include <TFT_eSPI.h>

#include "console_logic.h"
#include "snake_logic.h"

constexpr int8_t GridWidth = 32;
constexpr int8_t GridHeight = 22;
constexpr int16_t CellSize = 10;
constexpr int16_t PlayfieldTop = 20;
constexpr uint16_t NormalTickMs = 180;
constexpr uint16_t FastTickMs = 70;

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

uint32_t lastTickAt = 0;
uint16_t lastRenderedScore = 0xffff;
GameState lastRenderedState = GameState::GameOver;
bool lastUp = false;
bool lastDown = false;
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
  } else {
    handleComingSoon();
  }
}
