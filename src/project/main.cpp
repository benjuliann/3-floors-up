// Minimal source file that allows the pipeline to pass.

#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "DamageType.hpp"
#include "DarkRoom.hpp"
#include "Hall.hpp"
#include "Inventory.hpp"
#include "Item.hpp"
#include "Key.hpp"
#include "Room.hpp"
#include "Torch.hpp"
#include "Weapon.hpp"

/**
 * @class Player
 * @brief Temporary minimal player: where they are and what they carry.
 */
class Player {
 public:
  Room* room = nullptr;
  Inventory inventory;
};

namespace {

const int MAX_MOVES = 100;

void printHelp() {
  std::cout << "Commands:\n"
            << "  look              describe the room\n"
            << "  go <direction>    move (north, south, east, west, up, down)\n"
            << "  take <item>       pick up an item\n"
            << "  drop <item>       drop an item\n"
            << "  use <item>        use an item (torch, key)\n"
            << "  inventory         list what you carry\n"
            << "  help              show this list\n"
            << "  quit              leave the game\n";
}

void move(Player& player, const std::string& direction) {
  Room* next = player.room->getExit(direction);
  if (next == nullptr) {
    std::cout << "You can't go that way.\n";
    return;
  }
  if (next->isLocked()) {
    std::cout << "The way " << direction << " is locked.\n";
    return;
  }
  player.room = next;
  next->onEnter(player);
  std::cout << next->describe() << "\n";
}

void take(Player& player, const std::string& name) {
  if (player.inventory.isFull()) {
    std::cout << "You can't carry any more.\n";
    return;
  }
  std::unique_ptr<Item> item = player.room->removeItem(name);
  if (!item) {
    std::cout << "You don't see a " << name << " here.\n";
    return;
  }
  player.inventory.add(std::move(item));
  std::cout << "You take the " << name << ".\n";
}

void drop(Player& player, const std::string& name) {
  std::unique_ptr<Item> item = player.inventory.remove(name);
  if (!item) {
    std::cout << "You aren't carrying a " << name << ".\n";
    return;
  }
  player.room->addItem(std::move(item));
  std::cout << "You drop the " << name << ".\n";
}

void use(Player& player, const std::string& name) {
  Item* item = player.inventory.find(name);
  if (item == nullptr) {
    std::cout << "You aren't carrying a " << name << ".\n";
    return;
  }
  item->use(player, *player.room);
  std::cout << "You use the " << name << ".\n";
  std::cout << player.room->describe() << "\n";
}

}  // namespace

int main() {
  // ----- World setup -----
  std::vector<std::unique_ptr<Room>> rooms;
  rooms.push_back(std::make_unique<Hall>(
      "Gate", "After the rigourous journey, here you are the foot of the tower."));
  rooms.push_back(std::make_unique<Hall>(
      "Courtyard", "An open courtyard."));
  rooms.push_back(std::make_unique<DarkRoom>(
      "Armory", "Every wall surrounded by racks of old weapons."));
  rooms.push_back(std::make_unique<Hall>(
      "Library", "Dusty shelves and aging books."));
  rooms.push_back(std::make_unique<Hall>(
      "Summit", "The top of the tower! Congrats!"));

  Room* gate = rooms[0].get();
  Room* courtyard = rooms[1].get();
  Room* armory = rooms[2].get();
  Room* library = rooms[3].get();
  Room* summit = rooms[4].get();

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
  armory->addItem(std::make_unique<Weapon>(
      "hammer", "A heavy iron hammer.", 10, DamageType::Blunt));
  library->addItem(std::make_unique<Key>("key", "A rusty iron key."));

  Player player;
  player.room = gate;

  // ----- Game loop -----
  std::cout << "THREE FLOORS UP! Type 'help' for commands.\n\n"
            << gate->describe() << "\n";

  int moves = 0;
  std::string line;
  while (moves < MAX_MOVES && std::cout << "\n> " &&
         std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string verb;
    std::string arg;
    input >> verb;
    std::getline(input >> std::ws, arg);
    if (verb.empty()) {
      continue;
    }
    ++moves;

    if (verb == "quit") {
      break;
    } else if (verb == "help") {
      printHelp();
    } else if (verb == "look") {
      std::cout << player.room->describe() << "\n";
    } else if (verb == "inventory" || verb == "inv") {
      std::string items = player.inventory.list();
      if (items.empty()) {
        std::cout << "You carry nothing.\n";
      } else {
        std::cout << "You carry: " << items << "\n";
      }
    } else if (arg.empty()) {
      std::cout << "Do what with what? Type 'help'.\n";
    } else if (verb == "go" || verb == "move") {
      move(player, arg);
    } else if (verb == "take") {
      take(player, arg);
    } else if (verb == "drop") {
      drop(player, arg);
    } else if (verb == "use") {
      use(player, arg);
    } else {
      std::cout << "Unknown command. Type 'help'.\n";
    }

    if (player.room == summit) {
      std::cout << "\nAt last, you're reached the summit. YOU WIN!\n";
      break;
    }
  }

  if (moves >= MAX_MOVES) {
    std::cout << "\nYou ran out of moves. Game over.\n";
  }
  std::cout << "Goodbye!\n";
  return 0;
}