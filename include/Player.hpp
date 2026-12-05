/**
 * @file Player.hpp
 * @brief The player: where they are and what they carry.
 *
 * NOTE: This is a minimal version moved out of main.cpp so the commands
 * and Game can use it. When merging, prefer the full Player implementation
 * from the characters branch (HP, equip, attack, ...).
 */
#ifndef PLAYER_HPP_INCLUDED
#define PLAYER_HPP_INCLUDED

#include "Inventory.hpp"

class Room;

/**
 * @class Player Player.hpp "Player.hpp"
 * @brief The person the user controls.
 */
class Player {
 public:
  /**
   * @brief Moves the player to a new room.
   * @param room the room to move to (not owned).
   */
  void moveTo(Room* room);

  /** @return the room the player is in, or nullptr before the game starts */
  Room* getCurrentRoom() const;

  /** @return the player's inventory */
  Inventory& getInventory();

 private:
  Room* currentRoom = nullptr;
  Inventory inventory;
};

#endif  // PLAYER_HPP_INCLUDED
