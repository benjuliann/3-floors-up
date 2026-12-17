/**
 * @file Talk.hpp
 * @brief Command that speaks to someone in the room.
 */
#ifndef TALK_HPP_INCLUDED
#define TALK_HPP_INCLUDED

#include <string>
#include <vector>

#include "Command.hpp"

/**
 * @class Talk
 * @brief "talk <name>": speaks to an NPC in the current room.
 */
class Talk : public Command {
 public:
  /**
   * @brief Prints what the named NPC says. Villagers may also hand over
   * a gift.
   * @param game the game being played.
   * @param args the name of the NPC to talk to.
   */
  void execute(Game& game, const std::vector<std::string>& args) override;
};

#endif  // TALK_HPP_INCLUDED
