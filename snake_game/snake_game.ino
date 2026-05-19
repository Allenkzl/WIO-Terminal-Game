#include <TFT_eSPI.h>

#include "snake_logic.h"

constexpr int8_t GridWidth = 32;
constexpr int8_t GridHeight = 22;
constexpr int16_t CellSize = 10;
constexpr int16_t PlayfieldTop = 20;
constexpr uint16_t NormalTickMs = 180;
constexpr uint16_t FastTickMs = 70;

constexpr uint16_t BackgroundColor = TFT_BLACK;
constexpr uint16_t GridColor = 0x18E3;
constexpr uint16_t SnakeHeadColor = TFT_GREEN;
constexpr uint16_t SnakeBodyColor = 0x05E0;
constexpr uint16_t FoodColor = TFT_RED;
constexpr uint16_t TextColor = TFT_WHITE;
constexpr uint16_t GameOverColor = TFT_ORANGE;

TFT_eSPI tft;
SnakeGame game(GridWidth, GridHeight);

uint32_t lastTickAt = 0;
uint16_t lastRenderedScore = 0xffff;
GameState lastRenderedState = GameState::GameOver;

static bool pressed(uint32_t pin) {
  return digitalRead(pin) == LOW;
}

static void setupButtons() {
  pinMode(WIO_5S_UP, INPUT_PULLUP);
  pinMode(WIO_5S_DOWN, INPUT_PULLUP);
  pinMode(WIO_5S_LEFT, INPUT_PULLUP);
  pinMode(WIO_5S_RIGHT, INPUT_PULLUP);
  pinMode(WIO_5S_PRESS, INPUT_PULLUP);
  pinMode(WIO_KEY_A, INPUT_PULLUP);
}

static void readDirection() {
  if (pressed(WIO_5S_UP)) {
    game.setDirection(Direction::Up);
  } else if (pressed(WIO_5S_DOWN)) {
    game.setDirection(Direction::Down);
  } else if (pressed(WIO_5S_LEFT)) {
    game.setDirection(Direction::Left);
  } else if (pressed(WIO_5S_RIGHT)) {
    game.setDirection(Direction::Right);
  }
}

static void drawCell(Cell cell, uint16_t color) {
  const int16_t x = cell.x * CellSize;
  const int16_t y = PlayfieldTop + cell.y * CellSize;
  tft.fillRect(x + 1, y + 1, CellSize - 2, CellSize - 2, color);
}

static void clearCell(Cell cell) {
  drawCell(cell, BackgroundColor);
}

static void drawScore() {
  if (game.score() == lastRenderedScore && game.state() == lastRenderedState) {
    return;
  }

  tft.fillRect(0, 0, 320, PlayfieldTop, BackgroundColor);
  tft.setTextColor(TextColor, BackgroundColor);
  tft.setTextSize(2);
  tft.setCursor(4, 2);
  tft.print("Score ");
  tft.print(game.score());

  lastRenderedScore = game.score();
  lastRenderedState = game.state();
}

static void drawBoard() {
  tft.fillScreen(BackgroundColor);

  for (int16_t x = 0; x < GridWidth * CellSize; x += CellSize) {
    tft.drawFastVLine(x, PlayfieldTop, GridHeight * CellSize, GridColor);
  }
  for (int16_t y = 0; y < GridHeight * CellSize; y += CellSize) {
    tft.drawFastHLine(0, PlayfieldTop + y, GridWidth * CellSize, GridColor);
  }

  drawCell(game.food(), FoodColor);
  for (uint16_t i = 0; i < game.length(); i += 1) {
    drawCell(game.segment(i), i == 0 ? SnakeHeadColor : SnakeBodyColor);
  }

  drawScore();

  if (game.state() == GameState::GameOver) {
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

static void drawGameStep(Cell previousHead) {
  if (!game.ateFoodLastStep()) {
    clearCell(game.lastTail());
  }

  drawCell(previousHead, SnakeBodyColor);
  drawCell(game.head(), SnakeHeadColor);

  if (game.ateFoodLastStep()) {
    drawCell(game.food(), FoodColor);
    drawScore();
  }

  if (game.state() == GameState::GameOver) {
    drawBoard();
  }
}

static void restartGame() {
  game.reset();
  lastRenderedScore = 0xffff;
  lastRenderedState = GameState::GameOver;
  drawBoard();
  lastTickAt = millis();
}

void setup() {
  Serial.begin(115200);
  setupButtons();

  tft.begin();
  tft.setRotation(3);
  restartGame();

  Serial.println("Snake game started");
}

void loop() {
  if (game.state() == GameState::GameOver) {
    if (pressed(WIO_5S_PRESS)) {
      delay(180);
      restartGame();
    }
    return;
  }

  readDirection();

  const uint16_t tickMs = pressed(WIO_KEY_A) ? FastTickMs : NormalTickMs;
  const uint32_t now = millis();
  if (now - lastTickAt >= tickMs) {
    const Cell previousHead = game.head();
    game.step();
    drawGameStep(previousHead);
    lastTickAt = now;
  }
}
