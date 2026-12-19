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
#include "Screens.hpp"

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
  // ---- Rooms (indices matter for the pointers below) ----
  rooms.push_back(std::make_unique<Hall>("Gate",
      R"ART(
+----------------------------------------------------------+
|                                                          |
|                       ║    ║                  ║     ║    |
|                       ║    ║ ═════════════════║  )  ║    |
|                   __.-║    ║ ║ ║ ║ ║ ║ ║ ║ ║ ║║ (@) ║ ,_.|
|            __.--''    ║    ║'║═║═║═║═║═║═║═║═║║  |  ║''  |
|      (ò_ó)     (-u-), ║    ║ ║ ║ ║ ║ ║ ║ ║ ║ ║║ =#= ║    |
|═--''  /|\      /(#)\| ║    ║ ║═║═║═║═║═║═║═║═║║     ║    |
|       / \       / \ | ║====║ ║ ║ ║ ║ ║ ║ ║ ║ ║║=====║    |
|              .           ,            ,               _  |
|       `            `             _           ``    `     |
|                .                                         |
+----------------------------------------------------------+
)ART"

      "After the rigorous journey, you stand at the foot of the tower. "
      "An iron gate blocks the way north."));

  rooms.push_back(std::make_unique<Hall>("Courtyard",
      R"ART(
+----------------------------------------------------------+
|═══════════════════════╗   ___   ╔════════════════════════|
|                       ║  /   \  ║                        |
|   ,@@@,               ║ |     | ║                ,@@@,   |
|  @@@@@@@              ║ |     | ║               @@@@@@@  |
|   '@@@'  ═════════════╝ |_____| ╚════════════    '@@@'   |
|    |||     ('~')         '  .  '                  |||    |
|    |||      /N\       _.-'~'-._                   |||    |
|   /|||\     / \     (~~~~~~~~~~~)    (ò_ó)       /|||\   |
|                      \_________/      /|\                |
|     ,          `              ,       / \     `        , |
|  ,      `         ,     .  ' .    `         ,     `      |
+----------------------------------------------------------+
)ART"
      "An open courtyard. A villager watches you warily."));

  rooms.push_back(std::make_unique<Hall>("Courtyard West",
    R"ART(
+----------------------------------------------------------+
|#═════####.####═#═#_##═X═#════#_.═X#═.#═══════════════════|
|##  # ######################         '#.                  |
|        '`'####X##  #X ###X   ,@@@,  #''                  .
|             ##         X##  @@@@@@@                      |
|       ═════#####═════════#═  '@@@'  \════════════════════|
|              _           '    |||           .            |
|     __                        |||        _               |
|      ''           ,       .  /|||\               (ò_ó)   |
|                    \.                             /|\    |
|              `        ,       ,           ''      / \    |
|  ,      `         ,     .  ' .    `         ,     `      |
+----------------------------------------------------------+
)ART"
      "A quiet corner of the courtyard, overgrown with ivy."));

  rooms.push_back(std::make_unique<Hall>("Courtyard East",
    R"ART(
+----------------------------------------------------------+
|══════════════════#═════####.####═#═#_##═X═#════#_.═X#═.#═|
|                      # ########### ##########XX# ##.X#'#.|
|               ,@@@,      '`'####    #X ###  ##X -#####''.|
|              @@@@@@@          ##         X##       `#\   |
|════════════   '@@@'     ═════####══════════#══════####\══|
|                |||       '  .               .            |
|                |||               _.X'~'-#_           '   |
|     (ò_ó)     /|||\       .    (~~~X~~~~#~~)    '' .     |
|      /|\                        \_X_______/           .  |
|      / \     `        ,       ,                          |
|  ,      `         ,     .  ' .    `         ,     `      |
+----------------------------------------------------------+
)ART"
      "A crumbling fountain sits in the east courtyard."));

  rooms.push_back(std::make_unique<ArenaRoom>(
      "Arena 1",
      R"ART(
+----------------------------------------------------------+
|  .----------------.                                      |
|  | YOU vs LETTUCE |                   ,@~@~@,            |
|  '----------------'                  @~@~@~~@            |
|                                        (`^´)             |
|       .-''''-.                        _/|#|\_            |
|      /   `   ` \                        / \              |
|     |   ||  || |                    ~~~~~~~~~~~~~        |
|      \    --  /                                          |
|    .--'------'--.        .-------------------------.     |
|   /   |      |   \       | select your weapon: use |     |
|  /    |      |    \      '-------------------------'     |
+----------------------------------------------------------+
)ART" "Floor 1. A sand-covered ring.",
      std::make_unique<Duelist>("Lettuce",
          "A towering duelist in leafy green armour.",
          20, 4, DamageType::Slash)));
  rooms.push_back(std::make_unique<DarkRoom>("Armoury",
    R"ART(
+----------------------------------------------------------+
|                                                          |
|                                                          |
|     .-' .-'                                              |
|  .-''.-'   '.-'                                          |
|    ___  _.-'                             .        ___    |
|   /   \                              .__.[]      /   \   |
|  |     | (ò_ó)     ═══ ─ ─  ·            ''     |     |  |
|  |     |  /|\      ═══ ─ ─  ·                   |     |  |
|  |_____|  / \      ═══ ─ ─  ·                   |_____|  |
|  `. ,   ...__                                            |
|  , `-..      ```--.                                      |
+----------------------------------------------------------+
)ART"
      "Every wall is lined with racks of old weapons."));

  rooms.push_back(std::make_unique<ArenaRoom>(
      "Arena 2",
      R"ART(
+----------------------------------------------------------+
|  .--------------.                        _____           |
|  | YOU vs ROCKY |                       /ò _ ó\          |
|  '--------------'                   _.-'\_____/'-._      |
|                                    (##)  |###|  (##)     |
|       .-''''-.                      ''   /###\   ''      |
|      /   `   ` \                        /_/ \_\          |
|     |   ||  || |                  ~~~~~~~~~~~~~~~~~~~    |
|      \    --  /                                          |
|    .--'------'--.        .-------------------------.     |
|   /   |      |   \       | select your weapon: use |     |
|  /    |      |    \      '-------------------------'     |
+----------------------------------------------------------+
)ART" "Floor 2. The floor is cracked from heavy blows.",
      std::make_unique<Duelist>("Rocky",
          "A hulking duelist with skin like stone.",
          25, 5, DamageType::Blunt)));

  rooms.push_back(std::make_unique<DarkRoom>("Dark Room 2",
      R"ART(
+----------------------------------------------------------+
|                                                          |
|                                      '  .                |
|     .-' .-'                        . ) ( '               |
|  .-''.-'   '.-'                     ( * )                |
|    ___  _.-'                      ' =[#]= .       ___    |
|   /   \                               ║          /   \   |
|  |     | (ò_ó)    ___  ___         '  ║  '      |     |  |
|  |     |  /|\    |_X_||_X_| ·      ,;:V:;,      |     |  |
|  |_____|  / \    |_X_||_X_|  ·   . `   ` .      |_____|  |
|  `. ,   ...__                                            |
|  , `-..      ```--.                                      |
+----------------------------------------------------------+
)ART" "A cramped storeroom, warm with old embers."));

  rooms.push_back(std::make_unique<ArenaRoom>(
      "Arena 3", R"ART(
+----------------------------------------------------------+
|  .----------------.                   /\ /\ /\ /\        |
|  | YOU vs ICE MAN |                  [  ò     ó  ]       |
|  '----------------'                  [___vvvvv___]       |
|                                      [##][###][##]       |
|       .-''''-.                         [##] [##]         |
|      /   `   ` \                       /__\ /__\         |
|     |   ||  || |                  ~~~~~~~~~~~~~~~~~~~    |
|      \    --  /                                          |
|    .--'------'--.        .-------------------------.     |
|   /   |      |   \       | select your weapon: use |     |
|  /    |      |    \      '-------------------------'     |
+----------------------------------------------------------+
)ART" "Floor 3. Frost creeps up the walls toward a golden door.",
      std::make_unique<Duelist>("Ice Man",
          "The champion of the tower, cold as winter.",
          30, 6, DamageType::Fire)));

  rooms.push_back(std::make_unique<Hall>("Winner Room",
      std::string(Screens::YOU_WIN) +
      "The top of the tower! Good luck has carried you here."));


  Room* gate       = rooms[0].get();
  Room* courtyard  = rooms[1].get();
  Room* courtWest  = rooms[2].get();
  Room* courtEast  = rooms[3].get();
  Room* arena1     = rooms[4].get();
  Room* armoury    = rooms[5].get();
  Room* arena2     = rooms[6].get();
  Room* darkRoom2  = rooms[7].get();
  Room* arena3     = rooms[8].get();
  Room* winnerRoom = rooms[9].get();
  summit = winnerRoom;  // reaching this room wins the game

  // ---- Exits ----
  gate->connect("north", courtyard);      courtyard->connect("south", gate);
  courtyard->connect("west", courtWest);  courtWest->connect("east", courtyard);
  courtyard->connect("east", courtEast);  courtEast->connect("west", courtyard);
  courtyard->connect("up", arena1);       arena1->connect("down", courtyard);

  arena1->connect("east", armoury);       armoury->connect("west", arena1);
  armoury->connect("east", arena2);       arena2->connect("west", armoury);
  arena2->connect("east", darkRoom2);     darkRoom2->connect("west", arena2);
  darkRoom2->connect("east", arena3);     arena3->connect("west", darkRoom2);
  arena3->connect("east", winnerRoom);    winnerRoom->connect("west", arena3);

  // ---- Locks ----
  courtyard->lock();   // the Gate: cut through it with the sword
  winnerRoom->lock();  // golden door: needs the Old Man's key

  // ---- NPCs ----
  gate->addNpc(std::make_unique<Villager>(
      "Old Man", "The old man who sent you to the tower.",
      "Three duelists hold the tower. Each one has a weakness. Good luck.",
      std::make_unique<Key>("key", R"ART(
  .-.
 ( o )====[]=[]
  '-'
)ART" "A golden key, warm in your hand.")));

  courtyard->addNpc(std::make_unique<Villager>(
      "Villager", "A nervous villager clutching a satchel.",
      "Take this. You'll need it more than I do.",
      std::make_unique<Potion>("potion", R"ART(
   _
  [_]
  / \
 (~~~)
  '-'
)ART" "A small red healing potion.", 15)));

  // ---- Items ----
  gate->addItem(std::make_unique<Torch>("torch", R"ART(
   ( )
  ( ' )
   \#/
    #
    #
   [_]
)ART" "A burning torch."));

  armoury->addItem(std::make_unique<Weapon>("hammer", R"ART(
  .-----.
  |#####|===================o
  '-----'
)ART" "A heavy iron hammer.", 10, DamageType::Blunt));

  darkRoom2->addItem(std::make_unique<Weapon>("fireblade", R"ART(
       ' ) ( ' ) ( ' ) (
     |\ ( ) ( ) ( ) ( )
 O===| >~~~~~~~~~~~~~~~~~~>
     |/
)ART" "A blade wreathed in flame.", 12, DamageType::Fire));
  // ---- Player start: already holding the sword ----
  player.getInventory().add(std::make_unique<Weapon>("sword", R"ART(
     |\
 O===| >==================>
     |/
)ART" "Your trusty sword.", 8, DamageType::Slash));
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
      << "An old man presses a sword and a golden key into your hands.\n"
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
      running = false;
    }
  }

  if (moves >= MAX_MOVES) {
    out << Screens::GAME_OVER << "\nYou ran out of moves.\n";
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
    out << Screens::victoryFor(opponent->getName()) << "\n"
    << "You defeated " << opponent->getName() << "!\n";
  } else {
    out << opponent->getName() << " strikes you down. "
        << "You have been defeated.\n"
        << Screens::GAME_OVER << "\n";
    running = false;
  }
  endDuel();
}

bool Game::isGameOver() const { return !running || moves >= MAX_MOVES; }
