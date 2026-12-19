#include "Weapon.hpp"

#include <iostream>
#include <string>

#include "Player.hpp"
#include "Room.hpp"

Weapon::Weapon(const std::string& name, const std::string& description,
               int damage, DamageType type)
    : Item(name, description), damage(damage), type(type) {}

void Weapon::use(Player& player, Room& room) {
  if (type == DamageType::Slash && room.getName() == "Gate" &&
      room.unlockExits()) {
    std::cout << "You hack through the iron gate. The way north is open!\n";
    return;
  }
  player.equip(getName());
  std::cout << "You ready the " << getName() << ".\n";
}
int Weapon::getDamage() const { return damage; }

DamageType Weapon::getType() const { return type; }
