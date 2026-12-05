#include <iostream>
#include "Weapon.hpp"
#include "Player.hpp"
#include "Room.hpp"

Weapon::Weapon(const std::string & name, const std::string & description, int damage, DamageType type)
    : Item(name, description), damage(damage), type(type) {}

void Weapon::use(Player & player, Room & room) {
    std::cout << "You can't use the " << getName() << " like that. "
              << "In a duel, type: attack " << getName() << "\n";
}

int Weapon::getDamage() const {
    return damage;
}

DamageType Weapon::getType() const {
    return type;
}
