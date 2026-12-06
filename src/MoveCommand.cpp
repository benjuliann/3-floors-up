/**
 * @file MoveCommand.cpp
 */
#include "MoveCommand.hpp"

#include <ostream>
#include <string>
#include <vector>

#include "Game.hpp"
#include "Player.hpp"
#include "Room.hpp"

void MoveCommand::execute(Game& game, const std::vector<std::string>& args) {
  std::ostream& out = game.output();
  if (args.empty()) {
    out << "Go where? (e.g. \"go north\")\n";
    return;
  }

  Player& player = game.getPlayer();
  Room* current = player.getCurrentRoom();
  const std::string& direction = args[0];

  Room* next = current->getExit(direction);
  if (next == nullptr) {
    out << "You can't go that way.\n";
    return;
  }
  if (next->isLocked()) {
    out << "The way " << direction << " is locked.\n";
    return;
  }

  player.moveTo(next);
  next->onEnter(player);  // e.g. ArenaRoom starts a duel
  out << next->describe() << "\n";
}
