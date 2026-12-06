/**
 * @file Command.hpp
 * @brief Abstract base class for every player command.
 */
#ifndef COMMAND_HPP_INCLUDED
#define COMMAND_HPP_INCLUDED

#include <string>
#include <vector>

class Game;

/**
 * @class Command
 * @brief A single action the player can type (move, look, take, ...).
 *
 * New commands are added as subclasses and registered with the
 * CommandParser, so Game never has to change (OCP).
 */
class Command {
 public:
  /** @brief Virtual destructor, so subclasses clean up through a base. */
  virtual ~Command() = default;

  /**
   * @brief Runs the command.
   * @param game the game being played.
   * @param args the words typed after the verb.
   */
  virtual void execute(Game& game, const std::vector<std::string>& args) = 0;  // NOLINT

  /**
   * @brief Checks whether the command can be used during a duel.
   * @return false by default.
   */
  virtual bool allowedInDuel() const;

 protected:
  /**
   * @brief Joins the arguments back into one name, e.g. {"fire", "blade"}
   * becomes "fire blade".
   * @param args the words typed after the verb.
   * @return the joined name, or "" if there were no arguments.
   */
  static std::string joinArgs(const std::vector<std::string>& args);
};

#endif  // COMMAND_HPP_INCLUDED
