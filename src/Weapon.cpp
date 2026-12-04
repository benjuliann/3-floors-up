#include "Weapon.hpp"

Weapon::Weapon(const std::string& name, const std::string& description,
               int damage, DamageType type)
    : Item(name, description), damage(damage), type(type) {}

void Weapon::use(Player& player, Room& room) {}

int Weapon::getDamage() const { return damage; }

DamageType Weapon::getType() const { return type; }
