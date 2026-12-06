/**
 * @file MoveCommand.hpp
 */
#ifndef MOVECOMMAND_HPP_INCLUDED
#define MOVECOMMAND_HPP_INCLUDED

#include <string>
#include <vector>

#include "Command.hpp"

/**
 * @class MoveCommand
 * @brief Moves the player in a direction, unless the exit is locked or doesn't exist. (M2 a1)
 */
class MoveCommand : public Command {
 public:
  /**
   * @brief Runs the command.
   * @param game the game being played.
   * @param args the words typed after the verb.
   */
  void execute(Game& game, const std::vector<std::string>& args) override;
};

#endif  // MOVECOMMAND_HPP_INCLUDED
