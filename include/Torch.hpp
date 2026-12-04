/**
 * @file Torch.hpp
 * @brief An item that lights dark rooms.
 */
#ifndef TORCH_HPP_INCLUDED
#define TORCH_HPP_INCLUDED

#include <string>

#include "Item.hpp"

/**
 * @class Torch Torch.hpp "Torch.hpp"
 * @brief Using a torch lights the room the player is in.
 */
class Torch : public Item {
 public:
  /**
   * @brief Creates a torch.
   * @param name The torch's name
   * @param description A short description
   */
  Torch(const std::string& name, const std::string& description);

  /**
   * @brief Lights the room.
   * @param player The player using the torch
   * @param room The room the player is in
   */
  void use(Player& player, Room& room) override;
};

#endif  // TORCH_HPP_INCLUDED
