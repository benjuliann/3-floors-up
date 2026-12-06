/**
 * @file ViewInventory.cpp
 * @brief Implementation of the ViewInventory command.
 */
#include "ViewInventory.hpp"

#include <ostream>

#include "Game.hpp"
#include "Inventory.hpp"
#include "Player.hpp"

void ViewInventory::execute(Game& game,
                            const std::vector<std::string>& /*args*/) {
  std::ostream& out = game.output();
  const std::string items = game.getPlayer().getInventory().list();

  if (items.empty()) {
    out << "Your bag is empty.\n";
    return;
  }

  out << "You are carrying: " << items << "\n";
  if (game.getPlayer().getInventory().isFull()) {
    out << "Your bag is full.\n";
  }
}

bool ViewInventory::allowedInDuel() const {
  return true;
}
