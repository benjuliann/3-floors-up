/**
 * @file QuitCommand.hpp
 */
#ifndef QUITCOMMAND_HPP_INCLUDED
#define QUITCOMMAND_HPP_INCLUDED

#include <string>
#include <vector>

#include "Command.hpp"

/**
 * @class QuitCommand
 * @brief Ends the game.
 */
class QuitCommand : public Command {
 public:
  /**
   * @brief Runs the command.
   * @param game the game being played.
   * @param args the words typed after the verb.
   */
  void execute(Game& game, const std::vector<std::string>& args) override;
};

#endif  // QUITCOMMAND_HPP_INCLUDED
