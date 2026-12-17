/**
 * @file Game.hpp
 * @brief Sets up the world and runs the main command loop.
 */
#ifndef GAME_HPP_INCLUDED
#define GAME_HPP_INCLUDED

#include <istream>
#include <memory>
#include <ostream>
#include <vector>

#include "CommandParser.hpp"
#include "Duel.hpp"
#include "Player.hpp"
#include "Room.hpp"

class Duelist;

/**
 * @class Game Game.hpp "Game.hpp"
 * @brief Owns the rooms, the player and the parser, and runs the loop.
 *
 * Takes its input and output streams in the constructor (DIP), so it can
 * be tested with std::stringstream instead of std::cin / std::cout.
 */
class Game {
 public:
  /** The most commands the player can use before losing. */
  static const int MAX_MOVES = 100;

  /**
   * @brief Builds the world and registers every command.
   * @param in where commands are read from.
   * @param out where messages are printed.
   */
  Game(std::istream& in, std::ostream& out);

  Game(const Game&) = delete;
  Game& operator=(const Game&) = delete;

  /**
   * @brief Prints the title and story, then wait for the player to press Enter.
   */
  void showIntro();

  /**
   * @brief Main loop: reads a line, parses it, runs the command and
   * counts the move until the game ends.
   */
  void run();

  /** @return the player */
  Player& getPlayer();

  /** @return the output stream, so commands can print messages */
  std::ostream& output();

  /** @brief Stops the game loop. */
  void quit();

  /**
   * @brief Starts a duel between the player and a duelist. While it runs,
   * only commands that are allowedInDuel() can be used.
   * @param opponent the duelist to fight (not owned).
   */
  void startDuel(Duelist& opponent);  // NOLINT

  /** @return the duel in progress, or nullptr if there isn't one */
  Duel* getDuel() const;

  /** @return the duelist being fought, or nullptr if there is no duel */
  Duelist* getOpponent() const;

  /** @brief Ends the current duel, if any, without a winner. */
  void endDuel();

  /**
   * @brief Checks for a win or a loss.
   * @return true if the player reached the summit, quit, was defeated in
   * a duel, or used MAX_MOVES commands.
   */
  bool isGameOver() const;

 private:
  /** @brief Creates the rooms, connects them, and places the items. */
  void buildWorld();

  /** @brief Registers every command verb with the parser. */
  void registerCommands();

  /**
   * @brief After each command, ends a finished duel: a win frees the player,
   * a loss ends the game.
   */
  void checkDuel();

  std::istream& in;
  std::ostream& out;
  std::vector<std::unique_ptr<Room>> rooms;
  Room* summit = nullptr;
  Player player;
  CommandParser parser;
  std::unique_ptr<Duel> activeDuel;
  Duelist* opponent = nullptr;
  int moves = 0;
  bool running = true;
};

#endif  // GAME_HPP_INCLUDED
