/**
 * @file Duel.cpp
 */
#include "Duel.hpp"

#include "Combatant.hpp"

Duel::Duel(Combatant& challenger, Combatant& opponent)
    : challenger(challenger), opponent(opponent) {}

void Duel::playRound() {
  if (isOver()) {
    return;
  }
  challenger.attack(opponent);
  if (!opponent.isDefeated()) {
    opponent.attack(challenger);
  }
}

bool Duel::isOver() const {
  return challenger.isDefeated() || opponent.isDefeated();
}

bool Duel::challengerWon() const {
  return isOver() && !challenger.isDefeated();
}
