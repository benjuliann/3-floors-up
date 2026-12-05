/**
 * @file Command.cpp
 */
#include "Command.hpp"

#include <string>
#include <vector>

bool Command::allowedInDuel() const {
  return false;
}

std::string Command::joinArgs(const std::vector<std::string>& args) {
  std::string joined;
  for (const std::string& word : args) {
    if (!joined.empty()) {
      joined += " ";
    }
    joined += word;
  }
  return joined;
}
