/**
 * @file Key.hpp
 * @brief An item that unlocks the doors of the room it is used in.
 */
#ifndef KEY_HPP_INCLUDED
#define KEY_HPP_INCLUDED

#include <string>

#include "Item.hpp"

/**
 * @class Key Key.hpp "Key.hpp"
 * @brief Using a key unlocks every room connected to the current room.
 */
class Key : public Item {
 public:
  /**
   * @brief Creates a key.
   * @param name The key's name
   * @param description A short description
   */
  Key(const std::string& name, const std::string& description);

  /**
   * @brief Unlocks the exits of the room.
   * @param player The player using the key
   * @param room The room the player is in
   */
  void use(Player& player, Room& room) override;
};

#endif  // KEY_HPP_INCLUDED
