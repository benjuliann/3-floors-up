/**
 * @file Use.hpp
 * @brief Command that uses an item from the player's inventory.
 */
#ifndef USE_HPP_INCLUDED
#define USE_HPP_INCLUDED

#include <string>
#include <vector>

#include "Command.hpp"

/**
 * @class Use
 * @brief "use <item>": uses a carried item on the current room.
 *
 * Each Item decides what using it does (Torch lights the room, Key unlocks
 * a door, ...), so Use never needs to know which kind of item it has (OCP).
 */
class Use : public Command {
 public:
  /**
   * @brief Finds the named item in the inventory and uses it.
   * @param game the game being played.
   * @param args the item's name, e.g. {"torch"} or {"fire", "blade"}.
   */
  void execute(Game& game, const std::vector<std::string>& args) override;

  /**
   * @brief Items such as potions can be used mid-fight.
   * @return true.
   */
  bool allowedInDuel() const override;
};

#endif  // USE_HPP_INCLUDED
