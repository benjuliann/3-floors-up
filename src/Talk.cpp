/**
 * @file Talk.cpp
 */
#include "Talk.hpp"

#include <ostream>
#include <string>
#include <vector>

#include "Game.hpp"
#include "NPC.hpp"
#include "Player.hpp"
#include "Room.hpp"

void Talk::execute(Game& game, const std::vector<std::string>& args) {
  std::ostream& out = game.output();
  if (args.empty()) {
    out << "Talk to whom? (usage: talk <name>)\n";
    return;
  }

  const std::string name = joinArgs(args);
  Player& player = game.getPlayer();
  NPC* npc = player.getCurrentRoom()->findNpc(name);
  if (npc == nullptr) {
    out << "There is no one called '" << name << "' here.\n";
    return;
  }

  // Villager and Duelist each override talk(), so no type checks (LSP).
  out << npc->talk(player) << "\n";
}
