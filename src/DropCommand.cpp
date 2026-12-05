/**
 * @file DropCommand.cpp
 */
#include "DropCommand.hpp"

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

void DropCommand::execute(Game& game, const std::vector<std::string>& args) {
  std::ostream& out = game.output();
  if (args.empty()) {
    out << "Drop what?\n";
    return;
  }

  std::string name = joinArgs(args);
  Player& player = game.getPlayer();

  std::unique_ptr<Item> item = player.getInventory().remove(name);
  if (!item) {
    out << "You aren't carrying a " << name << ".\n";
    return;
  }

  player.getCurrentRoom()->addItem(std::move(item));
  out << "You drop the " << name << ".\n";
}
