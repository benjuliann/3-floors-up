#ifndef DUELIST_HPP_INCLUDED
#define DUELIST_HPP_INCLUDED

#include <string>
#include "NPC.hpp"
#include "Combatant.hpp"

class Duelist : public NPC, public Combatant {
 public:
  Duelist(const std::string& name, const std::string& description,
          int hp, int damage, DamageType weakness);

  std::string talk(Player& player) override;
  void attack(Combatant& target) override;
  void takeDamage(int amount, DamageType type) override;
  bool isDefeated() const override;
  int getHp() const;

 private:
  int hp;
  int damage;
  DamageType weakness;
};

#endif  // DUELIST_HPP_INCLUDED
