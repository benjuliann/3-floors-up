#include "Player.hpp"

#include <string>

#include "Inventory.hpp"
#include "Weapon.hpp"

namespace {
const int FIST_DAMAGE = 1;
}

Player::Player(const std::string& name, const std::string& description,
               int maxHp)
    : Character(name, description), hp(maxHp), maxHp(maxHp) {}

bool Player::equip(const std::string& weaponName) {
  if (dynamic_cast<Weapon*>(inventory.find(weaponName)) == nullptr) {
    return false;
  }
  equippedWeapon = weaponName;
  return true;
}

void Player::heal(int amount) {
  hp += amount;
  if (hp > maxHp) {
    hp = maxHp;
  }
}

void Player::moveTo(Room* room) {
  previousRoom = currentRoom;
  currentRoom = room;
}

Room* Player::getCurrentRoom() const {
  return currentRoom;
}

Room* Player::getPreviousRoom() const {
  return previousRoom;
}

std::string Player::getEquippedWeapon() const {
  return equippedWeapon;
}

Inventory& Player::getInventory() {
  return inventory;
}

int Player::getHp() const {
  return hp;
}

void Player::attack(Combatant& target) {
  Weapon* weapon = dynamic_cast<Weapon*>(inventory.find(equippedWeapon));
  if (weapon == nullptr) {
    target.takeDamage(FIST_DAMAGE, DamageType::Blunt);
    return;
  }
  target.takeDamage(weapon->getDamage(), weapon->getType());
}

void Player::takeDamage(int amount, DamageType) {
  hp -= amount;
  if (hp < 0) {
    hp = 0;
  }
}

bool Player::isDefeated() const {
  return hp <= 0;
}
