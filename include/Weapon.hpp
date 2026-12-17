/**
 * @file Weapon.hpp
 * @brief An item that deals damage of a certain type.
 */
#ifndef WEAPON_HPP_INCLUDED
#define WEAPON_HPP_INCLUDED

#include <string>

#include "DamageType.hpp"
#include "Item.hpp"

/**
 * @class Weapon Weapon.hpp "Weapon.hpp"
 * @brief Has a damage amount and a damage type.
 */
class Weapon : public Item {
 public:
  /**
   * @brief Creates a weapon.
   * @param name The weapon's name
   * @param description A short description
   * @param damage How much damage it deals
   * @param type The kind of damage it deals
   */
  Weapon(const std::string& name, const std::string& description, int damage,
         DamageType type);

  /**
   * @brief Equips the weapon, so the player attacks with it in duels.
   * @param player The player equipping it
   * @param room Unused
   */
  void use(Player& player, Room& room) override;

  /** @return How much damage the weapon deals */
  int getDamage() const;

  /** @return The kind of damage the weapon deals */
  DamageType getType() const;

 private:
  int damage;
  DamageType type;
};

#endif  // WEAPON_HPP_INCLUDED
