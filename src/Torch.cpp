/**
 * @file Torch.cpp
 * @brief Implementation of the Torch item.
 */
#include "Torch.hpp"

#include <iostream>
#include <string>

#include "Room.hpp"

Torch::Torch(const std::string& name, const std::string& description)
    : Item(name, description) {}

void Torch::use(Player& /*player*/, Room& room) {
  if (room.light()) {
    std::cout << "You raise the torch. The shadows pull back...\n"
              << room.describe() << "\n";
  } else {
    std::cout << "You wave the torch around. It's already bright here.\n";
  }
}
