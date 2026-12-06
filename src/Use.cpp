/**
 * @file Use.cpp
 * @brief Implementation of the Use command.
 */
#include "Use.hpp"

#include <ostream>

#include "Game.hpp"
#include "Inventory.hpp"
#include "Item.hpp"
#include "Player.hpp"
#include "Room.hpp"

void Use::execute(Game& game, const std::vector<std::string>& args) {
  std::ostream& out = game.output();

  if (args.empty()) {
    out << "Use what?\n";
    return;
  }

  const std::string itemName = joinArgs(args);
  Player& player = game.getPlayer();
  Item* item = player.getInventory().find(itemName);

  if (item == nullptr) {
    out << "You don't have a " << itemName << ".\n";
    return;
  }

  item->use(player, *player.getCurrentRoom());
}

bool Use::allowedInDuel() const {
  return true;
}
