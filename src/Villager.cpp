#include "Villager.hpp"
#include "Player.hpp"

Villager::Villager(const std::string& name, const std::string& description,
                   const std::string& dialogue, std::unique_ptr<Item> gift)
    : NPC(name, description), dialogue(dialogue), gift(std::move(gift)) {}

std::string Villager::talk(Player& player) {
  std::string reply = getName() + ": \"" + dialogue + "\"";

  if (gift) {
    Inventory& inventory = player.getInventory();

    if (inventory.isFull()) {
      reply += "\n" + getName() + " wants to give you the " + gift->getName() +
               ", but your hands are full. Drop something and come back.";
    } else {
      std::string giftName = gift->getName();  
      inventory.add(std::move(gift));
      reply += "\n" + getName() + " hands you the " + giftName + ".";
    }
  }

  return reply;
}