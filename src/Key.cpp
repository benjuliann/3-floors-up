#include "Key.hpp"
#include <iostream>
#include "Room.hpp"

Key::Key(const std::string& name, const std::string& description)
    : Item(name, description) {}

void Key::use(Player& player, Room& room) {
  if (room.getName() == "Arena 3" && room.unlockExits()) {
    std::cout << "The golden key turns with a heavy click. "
              << "The golden door swings open to the east!\n";
    return;
  }
  std::cout << "There's nothing here for the key to open.\n";
}
