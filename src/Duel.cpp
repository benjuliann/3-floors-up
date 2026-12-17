/**
 * @file Duel.cpp
 */
#include "Duel.hpp"

#include "Combatant.hpp"

Duel::Duel(Combatant& challenger, Combatant& opponent)
    : challenger(challenger), opponent(opponent) {}

void Duel::playerAttack() {
  if (!isOver()) {
    challenger.attack(opponent);
  }
}

void Duel::opponentTurn() {
  if (!isOver()) {
    opponent.attack(challenger);
  }
}

bool Duel::isOver() const {
  return challenger.isDefeated() || opponent.isDefeated();
}

bool Duel::playerWon() const {
  return isOver() && !challenger.isDefeated();
}
