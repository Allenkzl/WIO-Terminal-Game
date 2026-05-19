#include <cassert>
#include <iostream>

#include "game_console/sky_raid_logic.h"

static void test_initial_state_and_movement_bounds() {
  SkyRaidGame game;

  assert(game.state() == SkyRaidState::Playing);
  assert(game.score() == 0);
  assert(game.playerX() == SkyRaidGame::Width / 2);

  for (int i = 0; i < 40; i += 1) {
    game.moveLeft();
  }
  assert(game.playerX() == 0);

  for (int i = 0; i < 40; i += 1) {
    game.moveRight();
  }
  assert(game.playerX() == SkyRaidGame::Width - 1);
}

static void test_fire_and_bullet_moves() {
  SkyRaidGame game;

  game.fire();
  assert(game.bulletActive());
  assert(game.bulletY() == SkyRaidGame::PlayerY - 1);

  game.step();
  assert(game.bulletY() == SkyRaidGame::PlayerY - 2);
}

static void test_enemy_hit_scores() {
  SkyRaidGame game;

  game.setPlayerXForTest(4);
  game.spawnEnemyForTest(4, 4);
  game.setBulletForTest(4, 6);
  game.step();

  assert(game.score() == 1);
  assert(!game.bulletActive());
  assert(game.enemyCount() == 0);
}

static void test_enemy_collision_game_over() {
  SkyRaidGame game;

  game.setPlayerXForTest(3);
  game.spawnEnemyForTest(3, SkyRaidGame::PlayerY - 1);
  game.step();

  assert(game.state() == SkyRaidState::GameOver);
}

int main() {
  test_initial_state_and_movement_bounds();
  test_fire_and_bullet_moves();
  test_enemy_hit_scores();
  test_enemy_collision_game_over();

  std::cout << "sky raid logic tests passed\n";
}
