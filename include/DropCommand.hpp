/**
 * @file DropCommand.hpp
 */
#ifndef DROPCOMMAND_HPP_INCLUDED
#define DROPCOMMAND_HPP_INCLUDED

#include <string>
#include <vector>

#include "Command.hpp"

/**
 * @class DropCommand
 * @brief Moves an item from the inventory into the room. (M2 a3)
 */
class DropCommand : public Command {
 public:
  /**
   * @brief Runs the command.
   * @param game the game being played.
   * @param args the words typed after the verb.
   */
  void execute(Game& game, const std::vector<std::string>& args) override;
};

#endif  // DROPCOMMAND_HPP_INCLUDED
