#include "Potion.hpp"

Potion::Potion(const std::string& name, const std::string& description,
               int healAmount)
    : Item(name, description), healAmount(healAmount) {}

void Potion::use(Player& player, Room& room) {}

int Potion::getHealAmount() const { return healAmount; }
