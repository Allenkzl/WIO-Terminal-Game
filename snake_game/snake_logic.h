#pragma once

#include <stdint.h>

struct Cell {
  int8_t x;
  int8_t y;
};

enum class Direction : uint8_t {
  Up,
  Down,
  Left,
  Right,
};

enum class GameState : uint8_t {
  Playing,
  GameOver,
};

class SnakeGame {
public:
  static const uint16_t MaxCells = 32 * 24;

  SnakeGame(int8_t width, int8_t height) : width_(width), height_(height) {
    reset();
  }

  void reset() {
    state_ = GameState::Playing;
    direction_ = Direction::Right;
    pendingDirection_ = Direction::Right;
    score_ = 0;
    length_ = 4;
    foodSequence_ = 0;
    ateFoodLastStep_ = false;

    const int8_t centerX = width_ / 2;
    const int8_t centerY = height_ / 2;
    for (uint16_t i = 0; i < length_; i += 1) {
      snake_[i] = {static_cast<int8_t>(centerX - i), centerY};
    }
    lastTail_ = snake_[length_ - 1];

    placeFood();
    lastFood_ = food_;
  }

  void setDirection(Direction next) {
    if (!isOpposite(direction_, next)) {
      pendingDirection_ = next;
    }
  }

  void step() {
    if (state_ == GameState::GameOver) {
      return;
    }

    direction_ = pendingDirection_;
    const Cell next = nextHead();
    ateFoodLastStep_ = false;
    lastTail_ = snake_[length_ - 1];
    lastFood_ = food_;

    if (isWall(next) || occupies(next, length_)) {
      state_ = GameState::GameOver;
      return;
    }

    const bool ateFood = sameCell(next, food_);
    ateFoodLastStep_ = ateFood;
    const uint16_t newLength = ateFood && length_ < MaxCells ? length_ + 1 : length_;

    for (uint16_t i = newLength - 1; i > 0; i -= 1) {
      snake_[i] = snake_[i - 1];
    }
    snake_[0] = next;
    length_ = newLength;

    if (ateFood) {
      score_ += 1;
      placeFood();
    }
  }

  GameState state() const {
    return state_;
  }

  Direction direction() const {
    return direction_;
  }

  uint16_t score() const {
    return score_;
  }

  uint16_t length() const {
    return length_;
  }

  Cell head() const {
    return snake_[0];
  }

  Cell food() const {
    return food_;
  }

  Cell segment(uint16_t index) const {
    return snake_[index];
  }

  bool isSnakeCell(Cell cell) const {
    return occupies(cell, length_);
  }

  Cell lastTail() const {
    return lastTail_;
  }

  Cell lastFood() const {
    return lastFood_;
  }

  bool ateFoodLastStep() const {
    return ateFoodLastStep_;
  }

  void setFoodForTest(Cell food) {
    food_ = food;
  }

private:
  int8_t width_;
  int8_t height_;
  GameState state_;
  Direction direction_;
  Direction pendingDirection_;
  uint16_t score_;
  uint16_t length_;
  uint16_t foodSequence_;
  bool ateFoodLastStep_;
  Cell snake_[MaxCells];
  Cell food_;
  Cell lastTail_;
  Cell lastFood_;

  static bool sameCell(Cell a, Cell b) {
    return a.x == b.x && a.y == b.y;
  }

  static bool isOpposite(Direction current, Direction next) {
    return (current == Direction::Up && next == Direction::Down) ||
           (current == Direction::Down && next == Direction::Up) ||
           (current == Direction::Left && next == Direction::Right) ||
           (current == Direction::Right && next == Direction::Left);
  }

  Cell nextHead() const {
    Cell next = snake_[0];
    if (direction_ == Direction::Up) {
      next.y -= 1;
    } else if (direction_ == Direction::Down) {
      next.y += 1;
    } else if (direction_ == Direction::Left) {
      next.x -= 1;
    } else {
      next.x += 1;
    }
    return next;
  }

  bool isWall(Cell cell) const {
    return cell.x < 0 || cell.y < 0 || cell.x >= width_ || cell.y >= height_;
  }

  bool occupies(Cell cell, uint16_t count) const {
    for (uint16_t i = 0; i < count; i += 1) {
      if (sameCell(snake_[i], cell)) {
        return true;
      }
    }
    return false;
  }

  void placeFood() {
    for (uint16_t attempt = 0; attempt < MaxCells; attempt += 1) {
      const uint16_t candidate = static_cast<uint16_t>((foodSequence_ * 37 + attempt * 17 + 11) % MaxCells);
      const Cell cell = {
        static_cast<int8_t>(candidate % width_),
        static_cast<int8_t>(candidate / width_),
      };

      if (!occupies(cell, length_)) {
        food_ = cell;
        foodSequence_ += 1;
        return;
      }
    }
  }
};
