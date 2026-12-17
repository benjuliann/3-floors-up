/**
 * @file FleeCommand.cpp
 */
#include "FleeCommand.hpp"

#include <ostream>
#include <string>
#include <vector>

#include "Game.hpp"
#include "Player.hpp"
#include "Room.hpp"

void FleeCommand::execute(Game& game, const std::vector<std::string>&) {
  std::ostream& out = game.output();
  if (game.getDuel() == nullptr) {
    out << "There's nothing to flee from.\n";
    return;
  }

  game.endDuel();
  Player& player = game.getPlayer();
  Room* previous = player.getPreviousRoom();
  if (previous == nullptr) {
    out << "You break away from the duel.\n";
    return;
  }

  player.moveTo(previous);
  out << "You flee back the way you came.\n" << previous->describe() << "\n";
}

bool FleeCommand::allowedInDuel() const {
  return true;
}
