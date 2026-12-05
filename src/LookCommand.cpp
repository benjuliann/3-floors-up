/**
 * @file LookCommand.cpp
 */
#include "LookCommand.hpp"

#include <ostream>
#include <string>
#include <vector>

#include "Game.hpp"
#include "Inventory.hpp"
#include "Item.hpp"
#include "Player.hpp"
#include "Room.hpp"

void LookCommand::execute(Game& game, const std::vector<std::string>& args) {
  std::ostream& out = game.output();
  Player& player = game.getPlayer();

  // "look" on its own describes the room.
  if (args.empty()) {
    out << player.getCurrentRoom()->describe() << "\n";
    return;
  }

  // "look <item>" describes an item the player is carrying.
  std::string name = joinArgs(args);
  Item* item = player.getInventory().find(name);
  if (item == nullptr) {
    out << "You aren't carrying a " << name << ".\n";
    return;
  }
  out << item->getDescription() << "\n";
}
