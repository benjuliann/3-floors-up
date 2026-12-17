/**
 * @file AttackCommand.hpp
 * @brief Command that strikes the opponent in a duel.
 */
#ifndef ATTACKCOMMAND_HPP_INCLUDED
#define ATTACKCOMMAND_HPP_INCLUDED

#include <string>
#include <vector>

#include "Command.hpp"

/**
 * @class AttackCommand
 * @brief "attack": plays one round of the current duel and reports the
 * damage on both sides.
 */
class AttackCommand : public Command {
 public:
  /**
   * @brief Plays a round of the duel, or says there is no one to fight.
   * @param game the game being played.
   * @param args ignored; the command takes no arguments.
   */
  void execute(Game& game, const std::vector<std::string>& args) override;

  /**
   * @brief Attacking is the point of a duel.
   * @return true.
   */
  bool allowedInDuel() const override;
};

#endif  // ATTACKCOMMAND_HPP_INCLUDED
