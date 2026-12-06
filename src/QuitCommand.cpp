/**
 * @file QuitCommand.cpp
 */
#include "QuitCommand.hpp"

#include <ostream>
#include <string>
#include <vector>

#include "Game.hpp"

void QuitCommand::execute(Game& game, const std::vector<std::string>&) {
  game.output() << "Thanks for playing!\n";
  game.quit();
}
