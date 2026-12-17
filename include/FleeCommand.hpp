/**
 * @file FleeCommand.hpp
 * @brief Command that runs away from a duel.
 */
#ifndef FLEECOMMAND_HPP_INCLUDED
#define FLEECOMMAND_HPP_INCLUDED

#include <string>
#include <vector>

#include "Command.hpp"

/**
 * @class FleeCommand
 * @brief "flee": ends the current duel and moves the player back to the
 * room they came from. The duelist keeps any damage taken.
 */
class FleeCommand : public Command {
 public:
  /**
   * @brief Escapes the duel, or says there is nothing to flee from.
   * @param game the game being played.
   * @param args ignored; the command takes no arguments.
   */
  void execute(Game& game, const std::vector<std::string>& args) override;

  /**
   * @brief Fleeing only makes sense during a duel.
   * @return true.
   */
  bool allowedInDuel() const override;
};

#endif  // FLEECOMMAND_HPP_INCLUDED
