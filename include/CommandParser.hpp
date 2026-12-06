/**
 * @file CommandParser.hpp
 * @brief Turns a line of player input into a Command.
 */
#ifndef COMMANDPARSER_HPP_INCLUDED
#define COMMANDPARSER_HPP_INCLUDED

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Command.hpp"

/**
 * @struct ParsedCommand
 * @brief Holds the command that was created and its arguments.
 */
struct ParsedCommand {
  /** The created command, or nullptr if the verb is unknown. */
  std::unique_ptr<Command> command;
  /** The words typed after the verb. */
  std::vector<std::string> args;
};

/**
 * @class CommandParser
 * @brief Maps verbs (e.g. "take") to functions that create commands.
 */
class CommandParser {
 public:
  /** @brief A function that creates a new command. */
  using Factory = std::function<std::unique_ptr<Command>()>;

  /**
   * @brief Links a verb to a function that creates that command.
   * @param verb the word the player types, e.g. "take".
   * @param factory creates the command.
   */
  void registerCommand(const std::string& verb, Factory factory);

  /**
   * @brief Splits the input into a verb and arguments.
   * @param line the full line the player typed.
   * @return the matching command and its arguments. The command is
   * nullptr if the verb is unknown or the line is empty.
   */
  ParsedCommand parse(const std::string& line) const;

 private:
  std::map<std::string, Factory> factories;
};

#endif  // COMMANDPARSER_HPP_INCLUDED
