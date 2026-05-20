#pragma once

#include <stdint.h>

struct BlockCell {
  int8_t x;
  int8_t y;
};

enum class BlockPieceType : uint8_t {
  I,
  O,
  T,
  L,
  J,
  S,
  Z,
};

enum class BlocksState : uint8_t {
  Playing,
  GameOver,
};

class BlocksGame {
public:
  static const int8_t BoardWidth = 10;
  static const int8_t BoardHeight = 18;

  BlocksGame() {
    reset();
  }

  void reset() {
    for (int8_t y = 0; y < BoardHeight; y += 1) {
      for (int8_t x = 0; x < BoardWidth; x += 1) {
        board_[y][x] = false;
      }
    }
    state_ = BlocksState::Playing;
    score_ = 0;
    nextIndex_ = 0;
    spawnNext();
  }

  BlocksState state() const {
    return state_;
  }

  uint16_t score() const {
    return score_;
  }

  BlockPieceType activeType() const {
    return activeType_;
  }

  int8_t activeX() const {
    return activeX_;
  }

  int8_t activeY() const {
    return activeY_;
  }

  uint8_t rotation() const {
    return rotation_;
  }

  BlockCell activeCell(uint8_t index) const {
    BlockCell cell = shapeCell(activeType_, rotation_, index);
    cell.x += activeX_;
    cell.y += activeY_;
    return cell;
  }

  bool hasBoardCell(int8_t x, int8_t y) const {
    if (x < 0 || x >= BoardWidth || y < 0 || y >= BoardHeight) {
      return false;
    }
    return board_[y][x];
  }

  bool isActiveCell(int8_t x, int8_t y) const {
    for (uint8_t i = 0; i < 4; i += 1) {
      const BlockCell cell = activeCell(i);
      if (cell.x == x && cell.y == y) {
        return true;
      }
    }
    return false;
  }

  void setBoardCellForTest(int8_t x, int8_t y, bool filled) {
    if (x >= 0 && x < BoardWidth && y >= 0 && y < BoardHeight) {
      board_[y][x] = filled;
    }
  }

  void spawnNextForTest() {
    spawnNext();
  }

  void moveLeft() {
    tryMove(-1, 0, rotation_);
  }

  void moveRight() {
    tryMove(1, 0, rotation_);
  }

  void rotate() {
    tryMove(0, 0, static_cast<uint8_t>((rotation_ + 1) % 4));
  }

  bool softDrop() {
    if (state_ == BlocksState::GameOver) {
      return false;
    }
    if (tryMove(0, 1, rotation_)) {
      score_ += 1;
      return true;
    }
    lockPiece();
    return false;
  }

  void hardDrop() {
    while (state_ == BlocksState::Playing && tryMove(0, 1, rotation_)) {
      score_ += 2;
    }
    if (state_ == BlocksState::Playing) {
      lockPiece();
    }
  }

private:
  bool board_[BoardHeight][BoardWidth];
  BlocksState state_ = BlocksState::Playing;
  uint16_t score_ = 0;
  uint8_t nextIndex_ = 0;
  BlockPieceType activeType_ = BlockPieceType::I;
  int8_t activeX_ = 3;
  int8_t activeY_ = 0;
  uint8_t rotation_ = 0;

  static BlockPieceType sequence(uint8_t index) {
    static const BlockPieceType pieces[7] = {
      BlockPieceType::I,
      BlockPieceType::O,
      BlockPieceType::T,
      BlockPieceType::L,
      BlockPieceType::J,
      BlockPieceType::S,
      BlockPieceType::Z,
    };
    return pieces[index % 7];
  }

  static BlockCell rotateCell(BlockCell cell, uint8_t rotation) {
    for (uint8_t i = 0; i < rotation; i += 1) {
      const int8_t oldX = cell.x;
      cell.x = static_cast<int8_t>(3 - cell.y);
      cell.y = oldX;
    }
    return cell;
  }

  static BlockCell shapeCell(BlockPieceType type, uint8_t rotation, uint8_t index) {
    BlockCell cell = {0, 0};
    if (type == BlockPieceType::I) {
      const BlockCell cells[4] = {{0, 1}, {1, 1}, {2, 1}, {3, 1}};
      cell = cells[index];
    } else if (type == BlockPieceType::O) {
      const BlockCell cells[4] = {{1, 0}, {2, 0}, {1, 1}, {2, 1}};
      return cells[index];
    } else if (type == BlockPieceType::T) {
      const BlockCell cells[4] = {{1, 0}, {0, 1}, {1, 1}, {2, 1}};
      cell = cells[index];
    } else if (type == BlockPieceType::L) {
      const BlockCell cells[4] = {{2, 0}, {0, 1}, {1, 1}, {2, 1}};
      cell = cells[index];
    } else if (type == BlockPieceType::J) {
      const BlockCell cells[4] = {{0, 0}, {0, 1}, {1, 1}, {2, 1}};
      cell = cells[index];
    } else if (type == BlockPieceType::S) {
      const BlockCell cells[4] = {{1, 0}, {2, 0}, {0, 1}, {1, 1}};
      cell = cells[index];
    } else {
      const BlockCell cells[4] = {{0, 0}, {1, 0}, {1, 1}, {2, 1}};
      cell = cells[index];
    }
    return rotateCell(cell, rotation);
  }

  bool collides(int8_t x, int8_t y, uint8_t rotation) const {
    for (uint8_t i = 0; i < 4; i += 1) {
      BlockCell cell = shapeCell(activeType_, rotation, i);
      cell.x += x;
      cell.y += y;
      if (cell.x < 0 || cell.x >= BoardWidth || cell.y < 0 || cell.y >= BoardHeight) {
        return true;
      }
      if (board_[cell.y][cell.x]) {
        return true;
      }
    }
    return false;
  }

  bool tryMove(int8_t dx, int8_t dy, uint8_t rotation) {
    const int8_t nextX = static_cast<int8_t>(activeX_ + dx);
    const int8_t nextY = static_cast<int8_t>(activeY_ + dy);
    if (collides(nextX, nextY, rotation)) {
      return false;
    }
    activeX_ = nextX;
    activeY_ = nextY;
    rotation_ = rotation;
    return true;
  }

  void lockPiece() {
    for (uint8_t i = 0; i < 4; i += 1) {
      const BlockCell cell = activeCell(i);
      if (cell.y >= 0 && cell.y < BoardHeight && cell.x >= 0 && cell.x < BoardWidth) {
        board_[cell.y][cell.x] = true;
      }
    }
    clearRows();
    spawnNext();
  }

  void clearRows() {
    uint8_t cleared = 0;
    for (int8_t y = BoardHeight - 1; y >= 0; y -= 1) {
      bool full = true;
      for (int8_t x = 0; x < BoardWidth; x += 1) {
        if (!board_[y][x]) {
          full = false;
          break;
        }
      }
      if (full) {
        cleared += 1;
        for (int8_t pullY = y; pullY > 0; pullY -= 1) {
          for (int8_t x = 0; x < BoardWidth; x += 1) {
            board_[pullY][x] = board_[pullY - 1][x];
          }
        }
        for (int8_t x = 0; x < BoardWidth; x += 1) {
          board_[0][x] = false;
        }
        y += 1;
      }
    }
    if (cleared > 0) {
      score_ += static_cast<uint16_t>(cleared * 100);
    }
  }

  void spawnNext() {
    activeType_ = sequence(nextIndex_);
    nextIndex_ = static_cast<uint8_t>((nextIndex_ + 1) % 7);
    activeX_ = 3;
    activeY_ = 0;
    rotation_ = 0;
    if (collides(activeX_, activeY_, rotation_)) {
      state_ = BlocksState::GameOver;
    }
  }
};
