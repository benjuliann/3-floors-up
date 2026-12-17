/**
 * @file Attack.hpp
 * @brief Command that challenges a duelist or strikes during a duel.
 */
#ifndef ATTACK_HPP_INCLUDED
#define ATTACK_HPP_INCLUDED

#include <string>
#include <vector>

#include "Command.hpp"

/**
 * @class Attack
 * @brief "attack" during a duel plays one exchange of blows.
 * "attack <name>" outside a duel challenges a duelist in the room.
 */
class Attack : public Command {
 public:
  /**
   * @brief Strikes the current opponent, or starts a duel with the named
   * duelist if there is no duel yet.
   * @param game the game being played.
   * @param args the name of the duelist to challenge, if any.
   */
  void execute(Game& game, const std::vector<std::string>& args) override;

  /**
   * @brief Attacking is the point of a duel.
   * @return true.
   */
  bool allowedInDuel() const override;
};

#endif  // ATTACK_HPP_INCLUDED
