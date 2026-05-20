#include <cassert>
#include <iostream>

#include "game_console/sky_raid_logic.h"

static void test_initial_state_and_movement_bounds() {
  SkyRaidGame game;

  assert(game.state() == SkyRaidState::Playing);
  assert(game.score() == 0);
  assert(game.playerX() == SkyRaidGame::Width / 2);
  assert(game.playerY() == SkyRaidGame::DefaultPlayerY);

  for (int i = 0; i < 40; i += 1) {
    game.moveLeft();
  }
  assert(game.playerX() == 1);

  for (int i = 0; i < 40; i += 1) {
    game.moveRight();
  }
  assert(game.playerX() == SkyRaidGame::Width - 2);

  for (int i = 0; i < 40; i += 1) {
    game.moveUp();
  }
  assert(game.playerY() == 2);

  for (int i = 0; i < 40; i += 1) {
    game.moveDown();
  }
  assert(game.playerY() == SkyRaidGame::Height - 2);
}

static void test_fire_and_bullet_moves() {
  SkyRaidGame game;

  game.fire();
  assert(game.bulletActive());
  assert(game.bulletY() == SkyRaidGame::DefaultPlayerY - 1);

  game.step();
  assert(game.bulletY() == SkyRaidGame::DefaultPlayerY - 2);
}

static void test_fire_uses_current_player_position() {
  SkyRaidGame game;

  game.setPlayerXForTest(5);
  game.setPlayerYForTest(10);
  game.fire();

  assert(game.bulletX() == 5);
  assert(game.bulletY() == 9);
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
  game.setPlayerYForTest(8);
  game.spawnEnemyForTest(3, 6);
  game.step();

  assert(game.state() == SkyRaidState::GameOver);
}

static void test_enemy_near_ship_but_not_on_shape_does_not_game_over() {
  SkyRaidGame game;

  game.setPlayerXForTest(3);
  game.setPlayerYForTest(8);
  game.spawnEnemyForTest(2, 6);
  game.step();

  assert(game.state() == SkyRaidState::Playing);
}

static void test_enemy_reaching_bottom_does_not_game_over() {
  SkyRaidGame game;

  game.setPlayerXForTest(3);
  game.setPlayerYForTest(8);
  game.spawnEnemyForTest(12, SkyRaidGame::Height - 2);
  game.step();

  assert(game.state() == SkyRaidState::Playing);
  assert(game.enemyCount() == 1);

  game.step();

  assert(game.state() == SkyRaidState::Playing);
  assert(game.enemyCount() == 0);
}

int main() {
  test_initial_state_and_movement_bounds();
  test_fire_and_bullet_moves();
  test_fire_uses_current_player_position();
  test_enemy_hit_scores();
  test_enemy_collision_game_over();
  test_enemy_near_ship_but_not_on_shape_does_not_game_over();
  test_enemy_reaching_bottom_does_not_game_over();

  std::cout << "sky raid logic tests passed\n";
}
