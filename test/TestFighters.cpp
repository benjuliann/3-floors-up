/**
 * @file TestFighters.cpp
 * @brief Unit tests for how Player and Duelist deal and take damage.
 */
#include <memory>
#include <string>

#include "DamageType.hpp"
#include "Duelist.hpp"
#include "Hall.hpp"
#include "Key.hpp"
#include "Player.hpp"
#include "Weapon.hpp"
#include "gtest/gtest.h"

namespace {
Player makePlayer() { return Player("Hero", "Our hero.", 30); }
}  // namespace

TEST(TestFighters, duelistTakesDoubleDamageFromWeakness) {
  Duelist foe("Rocky", "A rock.", 20, 4, DamageType::Blunt);
  foe.takeDamage(5, DamageType::Blunt);
  EXPECT_EQ(foe.getHp(), 10);
  foe.takeDamage(5, DamageType::Fire);
  EXPECT_EQ(foe.getHp(), 5);
}

TEST(TestFighters, duelistHpNeverGoesBelowZero) {
  Duelist foe("Rocky", "A rock.", 5, 4, DamageType::Blunt);
  EXPECT_FALSE(foe.isDefeated());
  foe.takeDamage(50, DamageType::Slash);
  EXPECT_EQ(foe.getHp(), 0);
  EXPECT_TRUE(foe.isDefeated());
}

TEST(TestFighters, duelistHitsPlayerForItsDamage) {
  Player player = makePlayer();
  Duelist foe("Rocky", "A rock.", 20, 4, DamageType::Blunt);
  foe.attack(player);
  EXPECT_EQ(player.getHp(), 26);
}

TEST(TestFighters, playerFightsWithFistsByDefault) {
  Player player = makePlayer();
  Duelist foe("Rocky", "A rock.", 20, 4, DamageType::Fire);
  EXPECT_EQ(player.getEquippedWeapon(), "");
  player.attack(foe);
  EXPECT_EQ(foe.getHp(), 19);
}

TEST(TestFighters, usingAWeaponEquipsIt) {
  Player player = makePlayer();
  Hall hall("Hall", "A hall.");
  player.getInventory().add(std::make_unique<Weapon>(
      "hammer", "Heavy.", 10, DamageType::Blunt));
  player.getInventory().find("hammer")->use(player, hall);
  EXPECT_EQ(player.getEquippedWeapon(), "hammer");

  Duelist foe("Rocky", "A rock.", 30, 4, DamageType::Blunt);
  player.attack(foe);
  EXPECT_EQ(foe.getHp(), 10);
}

TEST(TestFighters, cannotEquipMissingOrNonWeaponItems) {
  Player player = makePlayer();
  player.getInventory().add(std::make_unique<Key>("key", "Rusty."));
  EXPECT_FALSE(player.equip("key"));
  EXPECT_FALSE(player.equip("sword"));
  EXPECT_EQ(player.getEquippedWeapon(), "");
}

TEST(TestFighters, droppedWeaponFallsBackToFists) {
  Player player = makePlayer();
  player.getInventory().add(std::make_unique<Weapon>(
      "hammer", "Heavy.", 10, DamageType::Blunt));
  ASSERT_TRUE(player.equip("hammer"));
  player.getInventory().remove("hammer");

  Duelist foe("Rocky", "A rock.", 20, 4, DamageType::Fire);
  player.attack(foe);
  EXPECT_EQ(foe.getHp(), 19);
}

TEST(TestFighters, playerHpStaysBetweenZeroAndMax) {
  Player player = makePlayer();
  player.takeDamage(10, DamageType::Slash);
  EXPECT_EQ(player.getHp(), 20);
  player.heal(50);
  EXPECT_EQ(player.getHp(), 30);
  player.takeDamage(99, DamageType::Slash);
  EXPECT_EQ(player.getHp(), 0);
  EXPECT_TRUE(player.isDefeated());
}

TEST(TestFighters, playerRemembersPreviousRoom) {
  Player player = makePlayer();
  Hall first("First", "One.");
  Hall second("Second", "Two.");
  EXPECT_EQ(player.getPreviousRoom(), nullptr);
  player.moveTo(&first);
  player.moveTo(&second);
  EXPECT_EQ(player.getCurrentRoom(), &second);
  EXPECT_EQ(player.getPreviousRoom(), &first);
}
