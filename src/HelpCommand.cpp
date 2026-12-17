/**
 * @file HelpCommand.cpp
 */
#include "HelpCommand.hpp"

#include <ostream>
#include <string>
#include <vector>

#include "Game.hpp"

void HelpCommand::execute(Game& game, const std::vector<std::string>&) {
  game.output()
      << "Commands:\n"
      << "  look             describe the room\n"
      << "  look <item>      examine an item you're carrying\n"
      << "  go <direction>   move (north, south, east, west, up, down)\n"
      << "  take <item>      pick up an item\n"
      << "  drop <item>      drop an item\n"
      << "  use <item>       use an item (torch, key, potion, weapon)\n"
      << "  talk <name>      talk to someone in the room\n"
      << "  attack <name>    challenge a duelist\n"
      << "  attack           strike your opponent in a duel\n"
      << "  flee             run from a duel back the way you came\n"
      << "  inventory        list what you carry\n"
      << "  help             show this list\n"
      << "  quit             leave the game\n";
}
