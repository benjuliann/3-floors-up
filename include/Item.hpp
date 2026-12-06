/**
 * @file Item.hpp
 * @brief Minimal abstract Item so that rooms can hold items.
 *
 * NOTE: This is a minimal version created on the world-rooms branch. When
 * merging, prefer the full Item implementation from the items branch.
 */
#ifndef ITEM_HPP_INCLUDED
#define ITEM_HPP_INCLUDED

#include <string>

class Player;
class Room;

/**
 * @class Item Item.hpp "Item.hpp"
 * @brief An object that can be found in a room and used by the player.
 */
class Item {
 public:
  /**
   * @brief Creates an item.
   * @param name The name of the item
   * @param description A short description of the item
   */
  Item(const std::string& name, const std::string& description);

  /** @brief Destructor */
  virtual ~Item();

  /** @return The item's name */
  std::string getName() const;

  /** @return The item's description */
  std::string getDescription() const;

  /**
   * @brief Uses the item.
   * @param player The player using the item
   * @param room The room the player is in
   */
  virtual void use(Player& player, Room& room) = 0;  // NOLINT

 private:
  std::string name;
  std::string description;
};

#endif  // ITEM_HPP_INCLUDED
