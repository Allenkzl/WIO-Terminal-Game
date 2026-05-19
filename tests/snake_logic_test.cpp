#include <cassert>
#include <iostream>

#include "snake_game/snake_logic.h"

static void test_initial_state() {
  SnakeGame game(32, 24);

  assert(game.state() == GameState::Playing);
  assert(game.score() == 0);
  assert(game.length() == 4);
  assert(game.direction() == Direction::Right);
  assert(game.head().x == 16);
  assert(game.head().y == 12);
}

static void test_movement_and_reverse_prevention() {
  SnakeGame game(32, 24);

  game.setDirection(Direction::Left);
  game.step();
  assert(game.direction() == Direction::Right);
  assert(game.head().x == 17);
  assert(game.head().y == 12);
  assert(game.lastTail().x == 13);
  assert(game.lastTail().y == 12);
  assert(!game.ateFoodLastStep());

  game.setDirection(Direction::Up);
  game.step();
  assert(game.direction() == Direction::Up);
  assert(game.head().x == 17);
  assert(game.head().y == 11);
}

static void test_food_growth_and_score() {
  SnakeGame game(32, 24);

  game.setFoodForTest({17, 12});
  game.step();

  assert(game.score() == 1);
  assert(game.length() == 5);
  assert(game.head().x == 17);
  assert(game.head().y == 12);
  assert(game.ateFoodLastStep());
  assert(game.lastFood().x == 17);
  assert(game.lastFood().y == 12);
  assert(!(game.food().x == 17 && game.food().y == 12));
}

static void test_wall_collision_and_restart() {
  SnakeGame game(32, 24);

  for (int i = 0; i < 20; i += 1) {
    game.step();
  }

  assert(game.state() == GameState::GameOver);

  game.reset();
  assert(game.state() == GameState::Playing);
  assert(game.score() == 0);
  assert(game.head().x == 16);
  assert(game.head().y == 12);
}

static void test_self_collision() {
  SnakeGame game(32, 24);

  game.setFoodForTest({17, 12});
  game.step();
  game.setFoodForTest({18, 12});
  game.step();
  game.setFoodForTest({18, 13});
  game.setDirection(Direction::Down);
  game.step();
  game.setDirection(Direction::Left);
  game.step();
  game.setDirection(Direction::Up);
  game.step();

  assert(game.state() == GameState::GameOver);
}

int main() {
  test_initial_state();
  test_movement_and_reverse_prevention();
  test_food_growth_and_score();
  test_wall_collision_and_restart();
  test_self_collision();

  std::cout << "snake logic tests passed\n";
}
