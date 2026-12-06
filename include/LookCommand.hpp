/**
 * @file LookCommand.hpp
 */
#ifndef LOOKCOMMAND_HPP_INCLUDED
#define LOOKCOMMAND_HPP_INCLUDED

#include <string>
#include <vector>

#include "Command.hpp"

/**
 * @class LookCommand
 * @brief Describes the current room, or an item in the inventory. (M2 a2)
 */
class LookCommand : public Command {
 public:
  /**
   * @brief Runs the command.
   * @param game the game being played.
   * @param args the words typed after the verb.
   */
  void execute(Game& game, const std::vector<std::string>& args) override;
};

#endif  // LOOKCOMMAND_HPP_INCLUDED
