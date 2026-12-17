/**
 * @file Attack.cpp
 */
#include "Attack.hpp"

#include <ostream>
#include <string>
#include <vector>

#include "Duel.hpp"
#include "Duelist.hpp"
#include "Game.hpp"
#include "NPC.hpp"
#include "Player.hpp"
#include "Room.hpp"

void Attack::execute(Game& game, const std::vector<std::string>& args) {
  std::ostream& out = game.output();
  Player& player = game.getPlayer();
  Duel* duel = game.getDuel();

  // No duel yet: "attack <name>" challenges someone in the room.
  if (duel == nullptr) {
    if (args.empty()) {
      out << "There's no one to fight here.\n";
      return;
    }
    const std::string name = joinArgs(args);
    NPC* npc = player.getCurrentRoom()->findNpc(name);
    if (npc == nullptr) {
      out << "There is no one called '" << name << "' here.\n";
      return;
    }
    // Only duelists fight; villagers just talk (ISP).
    Duelist* foe = dynamic_cast<Duelist*>(npc);
    if (foe == nullptr) {
      out << npc->getName() << " is not looking for a fight.\n";
      return;
    }
    if (foe->isDefeated()) {
      out << foe->getName() << " has already been beaten.\n";
      return;
    }
    game.startDuel(*foe);
    return;
  }

  // In a duel: one exchange of blows.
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

bool Attack::allowedInDuel() const {
  return true;
}
