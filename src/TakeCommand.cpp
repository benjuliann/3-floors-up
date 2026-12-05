/**
 * @file TakeCommand.cpp
 */
#include "TakeCommand.hpp"

#include <memory>
#include <ostream>
#include <string>
#include <utility>
#include <vector>

#include "Game.hpp"
#include "Inventory.hpp"
#include "Item.hpp"
#include "Player.hpp"
#include "Room.hpp"

void TakeCommand::execute(Game& game, const std::vector<std::string>& args) {
  std::ostream& out = game.output();
  if (args.empty()) {
    out << "Take what?\n";
    return;
  }

  std::string name = joinArgs(args);
  Player& player = game.getPlayer();
  Inventory& inventory = player.getInventory();

  if (inventory.isFull()) {
    out << "You can't carry any more.\n";
    return;
  }

  // DarkRoom::removeItem returns nullptr while the room is dark.
  std::unique_ptr<Item> item = player.getCurrentRoom()->removeItem(name);
  if (!item) {
    out << "You don't see a " << name << " here.\n";
    return;
  }

  inventory.add(std::move(item));
  out << "You take the " << name << ".\n";
}
