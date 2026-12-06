/**
 * @file CommandParser.cpp
 */
#include "CommandParser.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

void CommandParser::registerCommand(const std::string& verb,
                                    Factory factory) {
  factories[verb] = std::move(factory);
}

ParsedCommand CommandParser::parse(const std::string& line) const {
  ParsedCommand result;

  // Lower-case the input so "TAKE Torch" works the same as "take torch".
  std::string lowered = line;
  std::transform(lowered.begin(), lowered.end(), lowered.begin(),
                 [](unsigned char c) { return std::tolower(c); });

  std::istringstream words(lowered);
  std::string verb;
  if (!(words >> verb)) {
    return result;  // empty line
  }

  std::string word;
  while (words >> word) {
    result.args.push_back(word);
  }

  auto found = factories.find(verb);
  if (found != factories.end()) {
    result.command = found->second();
  }
  return result;
}
