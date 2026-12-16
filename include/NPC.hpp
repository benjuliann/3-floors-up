#ifndef NPC_H
#define NPC_H

#include <string>
#include "Character.hpp"

class Player;

class NPC : public Character {
 public:
  NPC(const std::string& name, const std::string& description);
  virtual std::string talk(Player& player) = 0;
};

#endif