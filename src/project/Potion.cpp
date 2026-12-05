#include <iostream>
#include "Potion.hpp"
#include "Player.hpp"
#include "Room.hpp"

Potion::Potion(const std::string & name, const std::string & description, int healAmount)
    : Item(name, description), healAmount(healAmount) {}

void Potion::use(Player & player, Room & room) {//
    player.heal(healAmount);
    std::cout << "You drink the " << getName() << " and recover "
              << healAmount << " HP.\n";
}
