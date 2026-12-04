/**
 * @file Potion.hpp
 * @brief An item that heals when used.
 */
#ifndef POTION_HPP_INCLUDED
#define POTION_HPP_INCLUDED

#include <string>

#include "Item.hpp"

/**
 * @class Potion Potion.hpp "Potion.hpp"
 * @brief Restores a fixed amount of health.
 */
class Potion : public Item {
 public:
  /**
   * @brief Creates a potion.
   * @param name The potion's name
   * @param description A short description
   * @param healAmount How much health it restores
   */
  Potion(const std::string& name, const std::string& description,
         int healAmount);

  /**
   * @brief Uses the potion. Does nothing until characters have health.
   * @param player The player using the potion
   * @param room The room the player is in
   */
  void use(Player& player, Room& room) override;

  /** @return How much health the potion restores */
  int getHealAmount() const;

 private:
  int healAmount;
};

#endif  // POTION_HPP_INCLUDED
