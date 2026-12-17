#ifndef PLAYER_HPP_INCLUDED
#define PLAYER_HPP_INCLUDED

#include <string>

#include "Character.hpp"
#include "Combatant.hpp"
#include "DamageType.hpp"
#include "Inventory.hpp"

class Room;

/** @brief The person the user controls. */
class Player : public Character, public Combatant {
 public:
  /** @brief Creates the player with full HP and an empty inventory. */
  Player(const std::string& name, const std::string& description, int maxHp);

  /** @brief Equips a weapon from the inventory. False if not carried. */
  bool equip(const std::string& weaponName);

  /** @brief Restores HP, up to maxHp. */
  void heal(int amount);

  /** @brief Moves the player to a new room. */
  void moveTo(Room* room);

  /** @return The room the player is in */
  Room* getCurrentRoom() const;

  /** @return The room the player was in before the last move, or nullptr */
  Room* getPreviousRoom() const;

  /** @return The name of the equipped weapon, or "" when fighting barehanded */
  std::string getEquippedWeapon() const;

  /** @return The player's inventory */
  Inventory& getInventory();

  /** @return The player's current HP */
  int getHp() const;

  /** @brief Hits the target with the equipped weapon's damage and type. */
  void attack(Combatant& target) override;  // NOLINT

  /** @brief Lowers HP by the amount. */
  void takeDamage(int amount, DamageType type) override;

  /** @return true if HP is 0 */
  bool isDefeated() const override;

 private:
  Room* currentRoom = nullptr;
  Room* previousRoom = nullptr;
  Inventory inventory;
  int hp;
  int maxHp;
  std::string equippedWeapon;
};

#endif  // PLAYER_HPP_INCLUDED
