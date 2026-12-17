#include "Duelist.hpp"

#include <string>

Duelist::Duelist(const std::string& name, const std::string& description,
                 int hp, int damage, DamageType weakness)
    : NPC(name, description), hp(hp), damage(damage), weakness(weakness) {}

std::string Duelist::talk(Player&) {
  if (isDefeated()) return getName() + " lies beaten and says nothing.";
  return getName() + ": \"You'll have to get through me first!\"";
}

void Duelist::attack(Combatant& target) {
  target.takeDamage(damage, DamageType::Slash);
}

void Duelist::takeDamage(int amount, DamageType type) {
  if (type == weakness) amount *= 2;
  hp -= amount;
  if (hp < 0) hp = 0;
}

bool Duelist::isDefeated() const { return hp <= 0; }

int Duelist::getHp() const { return hp; }
