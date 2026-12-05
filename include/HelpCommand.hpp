/**
 * @file HelpCommand.hpp
 */
#ifndef HELPCOMMAND_HPP_INCLUDED
#define HELPCOMMAND_HPP_INCLUDED

#include <string>
#include <vector>

#include "Command.hpp"

/**
 * @class HelpCommand
 * @brief Lists the available commands.
 */
class HelpCommand : public Command {
 public:
  /**
   * @brief Runs the command.
   * @param game the game being played.
   * @param args the words typed after the verb.
   */
  void execute(Game& game, const std::vector<std::string>& args) override;
};

#endif  // HELPCOMMAND_HPP_INCLUDED
