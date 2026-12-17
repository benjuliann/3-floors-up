/**
 * @file Game.cpp
 */
#include "Game.hpp"

#include <istream>
#include <memory>
#include <ostream>
#include <string>

#include "CommandParser.hpp"
#include "DamageType.hpp"
#include "DarkRoom.hpp"
#include "DropCommand.hpp"
#include "Hall.hpp"
#include "HelpCommand.hpp"
#include "Key.hpp"
#include "LookCommand.hpp"
#include "MoveCommand.hpp"
#include "QuitCommand.hpp"
#include "Room.hpp"
#include "TakeCommand.hpp"
#include "Torch.hpp"
#include "Use.hpp"
#include "ViewInventory.hpp"
#include "Weapon.hpp"

Game::Game(std::istream& in, std::ostream& out)
    : in(in),
      out(out),
      player("Challenger",
             "A lone challenger sent to take the tower back from its three "
             "duelists.",
             30) {
  buildWorld();
  registerCommands();
}

void Game::buildWorld() {
  rooms.push_back(std::make_unique<Hall>(
      "Gate",
      "After the rigourous journey, here you are the foot of the tower."));
  rooms.push_back(std::make_unique<Hall>("Courtyard", "An open courtyard."));
  rooms.push_back(std::make_unique<DarkRoom>(
      "Armory", "Every wall surrounded by racks of old weapons."));
  rooms.push_back(
      std::make_unique<Hall>("Library", "Dusty shelves and aging books."));
  rooms.push_back(
      std::make_unique<Hall>("Summit", "The top of the tower! Congrats!"));

  Room* gate = rooms[0].get();
  Room* courtyard = rooms[1].get();
  Room* armory = rooms[2].get();
  Room* library = rooms[3].get();
  summit = rooms[4].get();

  gate->connect("north", courtyard);
  courtyard->connect("south", gate);
  courtyard->connect("west", armory);
  armory->connect("east", courtyard);
  courtyard->connect("east", library);
  library->connect("west", courtyard);
  courtyard->connect("up", summit);
  summit->connect("down", courtyard);
  summit->lock();

  gate->addItem(std::make_unique<Torch>("torch", "A burning torch."));
  armory->addItem(std::make_unique<Weapon>("hammer", "A heavy iron hammer.", 10,
                                           DamageType::Blunt));
  library->addItem(std::make_unique<Key>("key", "A rusty iron key."));

  player.moveTo(gate);
}

void Game::registerCommands() {
  auto move = [] { return std::make_unique<MoveCommand>(); };
  parser.registerCommand("go", move);
  parser.registerCommand("move", move);
  parser.registerCommand("look",
                         [] { return std::make_unique<LookCommand>(); });
  parser.registerCommand("take",
                         [] { return std::make_unique<TakeCommand>(); });
  parser.registerCommand("drop",
                         [] { return std::make_unique<DropCommand>(); });

  parser.registerCommand("use", [] { return std::make_unique<Use>(); });
  auto inventory = [] { return std::make_unique<ViewInventory>(); };
  parser.registerCommand("inventory", inventory);
  parser.registerCommand("inv", inventory);
  parser.registerCommand("i", inventory);
  parser.registerCommand("help",
                         [] { return std::make_unique<HelpCommand>(); });
  parser.registerCommand("quit",
                         [] { return std::make_unique<QuitCommand>(); });
}

void Game::showIntro() {
  out << R"ART(
  ____    ______ _      ____   ____  _____   _____   _    _ _____
 |___ \  |  ____| |    / __ \ / __ \|  __ \ / ____| | |  | |  __ \
   __) | | |__  | |   | |  | | |  | | |__) | (___   | |  | | |__) |
  |__ <  |  __| | |   | |  | | |  | |  _  / \___ \  | |  | |  ___/
  ___) | | |    | |___| |__| | |__| | | \ \ ____) | | |__| | |
 |____/  |_|    |______\____/ \____/|_|  \_\_____/   \____/|_|

)ART"
      << "Three duelists have seized the tower, and the kingdom is falling.\n"
      << "An old man presses a sword and a worn necklace into your hands.\n"
      << "\"For luck,\" he says. \"Defeat all three, and save us.\"\n\n"
      << "Press Enter to continue...";

  std::string ignored;
  std::getline(in, ignored);
  out << "\n";
}

void Game::run() {
  out << "Type 'help' for commands.\n\n"
      << player.getCurrentRoom()->describe() << "\n";

  std::string line;
  while (!isGameOver() && out << "\n> " && std::getline(in, line)) {
    ParsedCommand parsed = parser.parse(line);
    if (parsed.command == nullptr) {
      if (line.find_first_not_of(" \t") != std::string::npos) {
        out << "Unknown command. Type 'help'.\n";
      }
      continue;
    }
    ++moves;
    parsed.command->execute(*this, parsed.args);

    if (player.getCurrentRoom() == summit) {
      out << "\nAt last, you've reached the summit. YOU WIN!\n";
      running = false;
    }
  }

  if (moves >= MAX_MOVES) {
    out << "\nYou ran out of moves. Game over.\n";
  }
  out << "Goodbye!\n";
}

Player& Game::getPlayer() { return player; }

std::ostream& Game::output() { return out; }

void Game::quit() { running = false; }

bool Game::isGameOver() const { return !running || moves >= MAX_MOVES; }
