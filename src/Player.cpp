/**
 * @file Player.cpp
 */
#include "Player.hpp"

#include "Inventory.hpp"

void Player::moveTo(Room* room) {
  currentRoom = room;
}

Room* Player::getCurrentRoom() const {
  return currentRoom;
}

Inventory& Player::getInventory() {
  return inventory;
}
