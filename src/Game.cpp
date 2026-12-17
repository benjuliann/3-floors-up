/**
 * @file Game.cpp
 */
#include "Game.hpp"

#include <istream>
#include <memory>
#include <ostream>
#include <string>

#include "ArenaRoom.hpp"
#include "Attack.hpp"
#include "CommandParser.hpp"
#include "DamageType.hpp"
#include "DarkRoom.hpp"
#include "DropCommand.hpp"
#include "Duel.hpp"
#include "Duelist.hpp"
#include "Flee.hpp"
#include "Hall.hpp"
#include "HelpCommand.hpp"
#include "Key.hpp"
#include "LookCommand.hpp"
#include "MoveCommand.hpp"
#include "QuitCommand.hpp"
#include "Room.hpp"
#include "Potion.hpp"
#include "TakeCommand.hpp"
#include "Talk.hpp"
#include "Torch.hpp"
#include "Use.hpp"
#include "ViewInventory.hpp"
#include "Villager.hpp"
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
  rooms.push_back(std::make_unique<ArenaRoom>(
      "Arena", "A sand-covered ring at the base of the tower.",
      std::make_unique<Duelist>("Lettuce",
                                "A towering duelist in leafy green armour.",
                                20, 4, DamageType::Blunt)));

  Room* gate = rooms[0].get();
  Room* courtyard = rooms[1].get();
  Room* armory = rooms[2].get();
  Room* library = rooms[3].get();
  summit = rooms[4].get();
  Room* arena = rooms[5].get();

  gate->connect("north", courtyard);
  courtyard->connect("south", gate);
  courtyard->connect("west", armory);
  armory->connect("east", courtyard);
  courtyard->connect("east", library);
  library->connect("west", courtyard);
  courtyard->connect("up", summit);
  summit->connect("down", courtyard);
  courtyard->connect("north", arena);
  arena->connect("south", courtyard);
  summit->lock();

  gate->addItem(std::make_unique<Torch>("torch", "A burning torch."));
  gate->addNpc(std::make_unique<Villager>(
      "Old Man", "The old man who sent you to the tower.",
      "Three duelists hold the tower. Each one has a weakness.",
      std::make_unique<Potion>("potion", "A small red healing potion.", 15)));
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
  parser.registerCommand("attack",
                         [] { return std::make_unique<Attack>(); });
  parser.registerCommand("flee",
                         [] { return std::make_unique<Flee>(); });
  parser.registerCommand("talk", [] { return std::make_unique<Talk>(); });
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
    if (activeDuel != nullptr && !parsed.command->allowedInDuel()) {
      out << "You can't do that in the middle of a duel! "
          << "Type 'attack' or 'flee'.\n";
      continue;
    }
    ++moves;
    parsed.command->execute(*this, parsed.args);
    checkDuel();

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

void Game::startDuel(Duelist& foe) {
  opponent = &foe;
  activeDuel = std::make_unique<Duel>(player, foe);
  out << foe.getName() << " steps forward and challenges you to a duel!\n"
      << "Type 'attack' to fight or 'flee' to run.\n";
}

Duel* Game::getDuel() const { return activeDuel.get(); }

Duelist* Game::getOpponent() const { return opponent; }

void Game::endDuel() {
  activeDuel.reset();
  opponent = nullptr;
}

void Game::checkDuel() {
  if (activeDuel == nullptr || !activeDuel->isOver()) {
    return;
  }
  if (activeDuel->playerWon()) {
    out << "You defeated " << opponent->getName() << "!\n";
  } else {
    out << opponent->getName() << " strikes you down. "
        << "You have been defeated. GAME OVER.\n";
    running = false;
  }
  endDuel();
}

bool Game::isGameOver() const { return !running || moves >= MAX_MOVES; }
