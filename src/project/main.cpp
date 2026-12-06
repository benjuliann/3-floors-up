// Minimal source file that allows the pipeline to pass.
#include <iostream>
#include "Game.hpp"

int main() {
  Game game(std::cin, std::cout);
  game.run();
  return 0;
}
