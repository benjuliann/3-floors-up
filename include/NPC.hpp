#ifndef NPC_HPP_INCLUDED
#define NPC_HPP_INCLUDED

#include <string>

#include "Character.hpp"

class Player;

class NPC : public Character {
 public:
  NPC(const std::string& name, const std::string& description);
  virtual std::string talk(Player& player) = 0;  // NOLINT
};

#endif  // NPC_HPP_INCLUDED
