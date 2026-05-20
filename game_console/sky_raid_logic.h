#pragma once

#include <stdint.h>

struct Enemy {
  int8_t x;
  int8_t y;
  bool active;
};

enum class SkyRaidState : uint8_t {
  Playing,
  GameOver,
};

class SkyRaidGame {
public:
  static const int8_t Width = 16;
  static const int8_t Height = 18;
  static const int8_t DefaultPlayerY = Height - 2;
  static const uint8_t MaxEnemies = 6;

  SkyRaidGame() {
    reset();
  }

  void reset() {
    state_ = SkyRaidState::Playing;
    score_ = 0;
    playerX_ = Width / 2;
    playerY_ = DefaultPlayerY;
    bulletActive_ = false;
    bulletX_ = 0;
    bulletY_ = 0;
    tick_ = 0;
    spawnIndex_ = 0;
    for (uint8_t i = 0; i < MaxEnemies; i += 1) {
      enemies_[i] = {0, 0, false};
    }
  }

  SkyRaidState state() const {
    return state_;
  }

  uint16_t score() const {
    return score_;
  }

  int8_t playerX() const {
    return playerX_;
  }

  int8_t playerY() const {
    return playerY_;
  }

  bool bulletActive() const {
    return bulletActive_;
  }

  int8_t bulletX() const {
    return bulletX_;
  }

  int8_t bulletY() const {
    return bulletY_;
  }

  uint8_t enemyCount() const {
    uint8_t count = 0;
    for (uint8_t i = 0; i < MaxEnemies; i += 1) {
      if (enemies_[i].active) {
        count += 1;
      }
    }
    return count;
  }

  Enemy enemy(uint8_t index) const {
    return enemies_[index];
  }

  void moveLeft() {
    if (playerX_ > 1) {
      playerX_ -= 1;
    }
  }

  void moveRight() {
    if (playerX_ < Width - 2) {
      playerX_ += 1;
    }
  }

  void moveUp() {
    if (playerY_ > 2) {
      playerY_ -= 1;
    }
  }

  void moveDown() {
    if (playerY_ < Height - 2) {
      playerY_ += 1;
    }
  }

  void fire() {
    if (!bulletActive_ && state_ == SkyRaidState::Playing) {
      bulletActive_ = true;
      bulletX_ = playerX_;
      bulletY_ = playerY_ - 1;
    }
  }

  void step() {
    if (state_ == SkyRaidState::GameOver) {
      return;
    }

    tick_ += 1;
    if (bulletActive_) {
      bulletY_ -= 1;
      if (bulletY_ < 0) {
        bulletActive_ = false;
      }
    }

    for (uint8_t i = 0; i < MaxEnemies; i += 1) {
      if (enemies_[i].active) {
        enemies_[i].y += 1;
      }
    }

    resolveBulletHits();
    resolvePlayerHits();
    removeMissedEnemies();

    if (tick_ % 5 == 0) {
      spawnEnemy();
    }
  }

  void setPlayerXForTest(int8_t x) {
    playerX_ = x;
  }

  void setPlayerYForTest(int8_t y) {
    playerY_ = y;
  }

  void setBulletForTest(int8_t x, int8_t y) {
    bulletActive_ = true;
    bulletX_ = x;
    bulletY_ = y;
  }

  void spawnEnemyForTest(int8_t x, int8_t y) {
    for (uint8_t i = 0; i < MaxEnemies; i += 1) {
      if (!enemies_[i].active) {
        enemies_[i] = {x, y, true};
        return;
      }
    }
  }

private:
  SkyRaidState state_ = SkyRaidState::Playing;
  uint16_t score_ = 0;
  int8_t playerX_ = Width / 2;
  int8_t playerY_ = DefaultPlayerY;
  bool bulletActive_ = false;
  int8_t bulletX_ = 0;
  int8_t bulletY_ = 0;
  uint16_t tick_ = 0;
  uint8_t spawnIndex_ = 0;
  Enemy enemies_[MaxEnemies];

  bool isPlayerShapeCell(int8_t x, int8_t y) const {
    return (x == playerX_ && y == playerY_ - 1) ||
           (y == playerY_ && x >= playerX_ - 1 && x <= playerX_ + 1);
  }

  void resolveBulletHits() {
    if (!bulletActive_) {
      return;
    }

    for (uint8_t i = 0; i < MaxEnemies; i += 1) {
      if (enemies_[i].active && enemies_[i].x == bulletX_ && enemies_[i].y == bulletY_) {
        enemies_[i].active = false;
        bulletActive_ = false;
        score_ += 1;
        return;
      }
    }
  }

  void resolvePlayerHits() {
    for (uint8_t i = 0; i < MaxEnemies; i += 1) {
      if (!enemies_[i].active) {
        continue;
      }
      const bool hitsShip = isPlayerShapeCell(enemies_[i].x, enemies_[i].y);
      if (hitsShip) {
        state_ = SkyRaidState::GameOver;
        return;
      }
    }
  }

  void removeMissedEnemies() {
    for (uint8_t i = 0; i < MaxEnemies; i += 1) {
      if (enemies_[i].active && enemies_[i].y >= Height) {
        enemies_[i].active = false;
      }
    }
  }

  void spawnEnemy() {
    for (uint8_t i = 0; i < MaxEnemies; i += 1) {
      if (!enemies_[i].active) {
        const int8_t x = static_cast<int8_t>((spawnIndex_ * 5 + 3) % Width);
        enemies_[i] = {x, 0, true};
        spawnIndex_ += 1;
        return;
      }
    }
  }
};
