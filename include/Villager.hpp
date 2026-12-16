#ifndef VILLAGER_H
#define VILLAGER_H

#include <memory>
#include <string>
#include "NPC.hpp"
#include "Item.hpp"

class Villager : public NPC {
 public:
  Villager(const std::string& name, const std::string& description,
           const std::string& dialogue, std::unique_ptr<Item> gift = nullptr);
  std::string talk(Player& player) override;

 private:
  std::string dialogue;
  std::unique_ptr<Item> gift;
};

#endif