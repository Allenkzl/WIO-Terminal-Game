#include <cassert>
#include <iostream>

#include "game_console/console_logic.h"

static void test_initial_state() {
  ConsoleMenu menu;

  assert(menu.screen() == ConsoleScreen::Home);
  assert(menu.selectedIndex() == 0);
  assert(menu.selectedGame() == GameId::Snake);
}

static void test_selection_wraps() {
  ConsoleMenu menu;

  menu.moveUp();
  assert(menu.selectedIndex() == 2);
  assert(menu.selectedGame() == GameId::SkyRaid);

  menu.moveDown();
  assert(menu.selectedIndex() == 0);
  assert(menu.selectedGame() == GameId::Snake);

  menu.moveDown();
  assert(menu.selectedIndex() == 1);
  assert(menu.selectedGame() == GameId::Blocks);
}

static void test_enter_selected_game() {
  ConsoleMenu menu;

  menu.enterSelected();
  assert(menu.screen() == ConsoleScreen::Snake);

  menu.goHome();
  menu.moveDown();
  menu.enterSelected();
  assert(menu.screen() == ConsoleScreen::ComingSoon);
  assert(menu.activeGame() == GameId::Blocks);

  menu.goHome();
  menu.moveDown();
  menu.enterSelected();
  assert(menu.screen() == ConsoleScreen::ComingSoon);
  assert(menu.activeGame() == GameId::SkyRaid);
}

static void test_back_to_home() {
  ConsoleMenu menu;

  menu.enterSelected();
  menu.goHome();
  assert(menu.screen() == ConsoleScreen::Home);
  assert(menu.selectedIndex() == 0);

  menu.moveDown();
  menu.enterSelected();
  menu.goHome();
  assert(menu.screen() == ConsoleScreen::Home);
  assert(menu.selectedIndex() == 1);
}

int main() {
  test_initial_state();
  test_selection_wraps();
  test_enter_selected_game();
  test_back_to_home();

  std::cout << "console logic tests passed\n";
}
