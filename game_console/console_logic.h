#pragma once

#include <stdint.h>

enum class GameId : uint8_t {
  Snake,
  Blocks,
  SkyRaid,
};

enum class ConsoleScreen : uint8_t {
  Home,
  Snake,
  Blocks,
  SkyRaid,
};

class ConsoleMenu {
public:
  static const uint8_t GameCount = 3;

  ConsoleMenu() {
    goHome();
  }

  ConsoleScreen screen() const {
    return screen_;
  }

  uint8_t selectedIndex() const {
    return selectedIndex_;
  }

  GameId selectedGame() const {
    return gameAt(selectedIndex_);
  }

  GameId activeGame() const {
    return activeGame_;
  }

  void moveUp() {
    if (screen_ != ConsoleScreen::Home) {
      return;
    }
    selectedIndex_ = selectedIndex_ == 0 ? GameCount - 1 : selectedIndex_ - 1;
  }

  void moveDown() {
    if (screen_ != ConsoleScreen::Home) {
      return;
    }
    selectedIndex_ = static_cast<uint8_t>((selectedIndex_ + 1) % GameCount);
  }

  void enterSelected() {
    if (screen_ != ConsoleScreen::Home) {
      return;
    }

    activeGame_ = selectedGame();
    if (activeGame_ == GameId::Blocks) {
      screen_ = ConsoleScreen::Blocks;
    } else if (activeGame_ == GameId::SkyRaid) {
      screen_ = ConsoleScreen::SkyRaid;
    } else {
      screen_ = ConsoleScreen::Snake;
    }
  }

  void goHome() {
    screen_ = ConsoleScreen::Home;
    activeGame_ = selectedGame();
  }

  static GameId gameAt(uint8_t index) {
    if (index == 1) {
      return GameId::Blocks;
    }
    if (index == 2) {
      return GameId::SkyRaid;
    }
    return GameId::Snake;
  }

  static const char* gameName(GameId game) {
    if (game == GameId::Blocks) {
      return "Blocks";
    }
    if (game == GameId::SkyRaid) {
      return "Sky Raid";
    }
    return "Snake";
  }

private:
  ConsoleScreen screen_ = ConsoleScreen::Home;
  uint8_t selectedIndex_ = 0;
  GameId activeGame_ = GameId::Snake;
};
