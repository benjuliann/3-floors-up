#ifndef COMBATANT_HPP_INCLUDED
#define COMBATANT_HPP_INCLUDED

#include "DamageType.hpp"

class Combatant {
 public:
  virtual ~Combatant() = default;
  virtual void attack(Combatant& target) = 0;  // NOLINT
  virtual void takeDamage(int amount, DamageType type) = 0;
  virtual bool isDefeated() const = 0;
};

#endif  // COMBATANT_HPP_INCLUDED
