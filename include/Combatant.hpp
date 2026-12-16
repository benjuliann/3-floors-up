#ifndef COMBATANT_H
#define COMBATANT_H

#include "DamageType.hpp"

class Combatant {
 public:
  virtual ~Combatant() = default;
  virtual void attack(Combatant& target) = 0;
  virtual void takeDamage(int amount, DamageType type) = 0;
  virtual bool isDefeated() const = 0;
};

#endif