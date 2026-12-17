/**
 * @file Duel.hpp
 * @brief A turn-based fight between two combatants.
 */
#ifndef DUEL_HPP_INCLUDED
#define DUEL_HPP_INCLUDED

#include "Combatant.hpp"

/**
 * @class Duel Duel.hpp "Duel.hpp"
 * @brief Runs the turns of a fight between a challenger and an opponent.
 *
 * Duel only knows about the Combatant interface, not Player or Duelist,
 * so any two fighters can duel (DIP). It does not print anything: the
 * commands decide what to tell the player (SRP).
 */
class Duel {
 public:
  /**
   * @brief Starts a duel. Neither fighter is owned by the duel.
   * @param challenger the fighter who attacks first (the player).
   * @param opponent the fighter who strikes back.
   */
  Duel(Combatant& challenger, Combatant& opponent);  // NOLINT

  /** @brief The challenger attacks. Does nothing once the duel is over. */
  void playerAttack();

  /** @brief The opponent attacks. Does nothing once the duel is over. */
  void opponentTurn();

  /** @return true once either fighter has been defeated */
  bool isOver() const;

  /** @return true if the duel is over and the challenger is still standing */
  bool playerWon() const;

 private:
  Combatant& challenger;
  Combatant& opponent;
};

#endif  // DUEL_HPP_INCLUDED
