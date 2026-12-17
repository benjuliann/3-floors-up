/**
 * @file Flee.cpp
 */
#include "Flee.hpp"

#include <ostream>
#include <string>
#include <vector>

#include "Duel.hpp"
#include "Duelist.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "Room.hpp"

void Flee::execute(Game& game, const std::vector<std::string>&) {
  std::ostream& out = game.output();
  Duel* duel = game.getDuel();
  if (duel == nullptr) {
    out << "You're not in a duel. There's nothing to flee from.\n";
    return;
  }

  // Turning your back costs you: the opponent gets a free strike.
  Player& player = game.getPlayer();
  Duelist& opponent = *game.getOpponent();
  duel->opponentTurn();
  out << opponent.getName() << " strikes as you turn to run. (You: "
      << player.getHp() << " HP)\n";
  if (duel->isOver()) {
    return;  // Game reports the defeat.
  }

  game.endDuel();
  Room* previous = player.getPreviousRoom();
  if (previous == nullptr) {
    out << "You slip away from the duel.\n";
    return;
  }
  player.moveTo(previous);
  out << "You slip away from the duel.\n" << previous->describe() << "\n";
}

bool Flee::allowedInDuel() const {
  return true;
}
