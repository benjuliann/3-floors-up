/**
 * @file AttackCommand.cpp
 */
#include "AttackCommand.hpp"

#include <ostream>
#include <string>
#include <vector>

#include "Duel.hpp"
#include "Duelist.hpp"
#include "Game.hpp"
#include "Player.hpp"

void AttackCommand::execute(Game& game, const std::vector<std::string>&) {
  std::ostream& out = game.output();
  Duel* duel = game.getDuel();
  if (duel == nullptr) {
    out << "There's no one to fight here.\n";
    return;
  }

  Player& player = game.getPlayer();
  Duelist& opponent = *game.getOpponent();
  std::string weapon = player.getEquippedWeapon();
  if (player.getInventory().find(weapon) == nullptr) {
    weapon = "fists";
  }

  duel->playerAttack();
  duel->opponentTurn();

  out << "You strike " << opponent.getName() << " with your " << weapon
      << ". (" << opponent.getName() << ": " << opponent.getHp()
      << " HP)\n";
  if (!opponent.isDefeated()) {
    out << opponent.getName() << " strikes back. (You: " << player.getHp()
        << " HP)\n";
  }
}

bool AttackCommand::allowedInDuel() const {
  return true;
}
