#include "Potion.hpp"

#include <iostream>
#include <string>

#include "Player.hpp"

Potion::Potion(const std::string& name, const std::string& description,
               int healAmount)
    : Item(name, description), healAmount(healAmount) {}

void Potion::use(Player& player, Room& /*room*/) {
  if (healAmount <= 0) {
    std::cout << "The " << getName() << " is empty.\n";
    return;
  }
  player.heal(healAmount);
  healAmount = 0;
  std::cout << "You drink the " << getName() << ". (You: " << player.getHp()
            << " HP)\n";
}

int Potion::getHealAmount() const { return healAmount; }
