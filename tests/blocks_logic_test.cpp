#include <cassert>
#include <iostream>

#include "game_console/blocks_logic.h"

static void test_initial_state_and_movement() {
  BlocksGame game;

  assert(game.state() == BlocksState::Playing);
  assert(game.score() == 0);
  assert(game.activeType() == BlockPieceType::I);
  assert(game.activeX() == 3);
  assert(game.activeY() == 0);

  game.moveLeft();
  assert(game.activeX() == 2);
  game.moveRight();
  game.moveRight();
  assert(game.activeX() == 4);
}

static void test_rotation_changes_cells() {
  BlocksGame game;
  BlockCell before = game.activeCell(1);

  game.rotate();
  BlockCell after = game.activeCell(1);

  assert(before.x != after.x || before.y != after.y);
}

static void test_hard_drop_locks_piece_and_scores_drop() {
  BlocksGame game;

  game.hardDrop();

  assert(game.score() > 0);
  assert(game.activeType() == BlockPieceType::O);
  assert(game.hasBoardCell(3, 17));
  assert(game.hasBoardCell(4, 17));
  assert(game.hasBoardCell(5, 17));
  assert(game.hasBoardCell(6, 17));
}

static void test_row_clear_scores() {
  BlocksGame game;

  for (int x = 0; x < BlocksGame::BoardWidth; x += 1) {
    if (x < 3 || x > 6) {
      game.setBoardCellForTest(x, 17, true);
    }
  }

  game.hardDrop();

  assert(game.score() >= 100);
  for (int x = 0; x < BlocksGame::BoardWidth; x += 1) {
    assert(!game.hasBoardCell(x, 17));
  }
}

static void test_game_over_when_spawn_blocked() {
  BlocksGame game;

  for (int x = 0; x < BlocksGame::BoardWidth; x += 1) {
    game.setBoardCellForTest(x, 0, true);
  }

  game.spawnNextForTest();
  assert(game.state() == BlocksState::GameOver);
}

int main() {
  test_initial_state_and_movement();
  test_rotation_changes_cells();
  test_hard_drop_locks_piece_and_scores_drop();
  test_row_clear_scores();
  test_game_over_when_spawn_blocked();

  std::cout << "blocks logic tests passed\n";
}
