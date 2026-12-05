/**
 * @file TakeCommand.hpp
 */
#ifndef TAKECOMMAND_HPP_INCLUDED
#define TAKECOMMAND_HPP_INCLUDED

#include <string>
#include <vector>

#include "Command.hpp"

/**
 * @class TakeCommand
 * @brief Moves an item from the room into the inventory. (M2 a3)
 */
class TakeCommand : public Command {
 public:
  /**
   * @brief Runs the command.
   * @param game the game being played.
   * @param args the words typed after the verb.
   */
  void execute(Game& game, const std::vector<std::string>& args) override;
};

#endif  // TAKECOMMAND_HPP_INCLUDED
