/**
 * @file TestDuel.cpp
 * @brief Unit tests for Duel, using simple stub fighters.
 */
#include "Combatant.hpp"
#include "DamageType.hpp"
#include "Duel.hpp"
#include "gtest/gtest.h"

namespace {
/** A fighter with fixed HP that always hits for the same damage. */
class StubFighter : public Combatant {
 public:
  StubFighter(int hp, int damage) : hp(hp), damage(damage) {}
  void attack(Combatant& target) override {  // NOLINT
    ++attacks;
    target.takeDamage(damage, DamageType::Slash);
  }
  void takeDamage(int amount, DamageType) override { hp -= amount; }
  bool isDefeated() const override { return hp <= 0; }

  int hp;
  int damage;
  int attacks = 0;
};
}  // namespace

TEST(TestDuel, newDuelIsNotOver) {
  StubFighter player(10, 3);
  StubFighter foe(10, 2);
  Duel duel(player, foe);
  EXPECT_FALSE(duel.isOver());
  EXPECT_FALSE(duel.playerWon());
}

TEST(TestDuel, playerAttackHitsOpponentOnly) {
  StubFighter player(10, 3);
  StubFighter foe(10, 2);
  Duel duel(player, foe);
  duel.playerAttack();
  EXPECT_EQ(foe.hp, 7);
  EXPECT_EQ(player.hp, 10);
  EXPECT_FALSE(duel.isOver());
}

TEST(TestDuel, opponentTurnHitsPlayerOnly) {
  StubFighter player(10, 3);
  StubFighter foe(10, 2);
  Duel duel(player, foe);
  duel.opponentTurn();
  EXPECT_EQ(player.hp, 8);
  EXPECT_EQ(foe.hp, 10);
}

TEST(TestDuel, defeatedOpponentCannotTakeTurn) {
  StubFighter player(10, 5);
  StubFighter foe(5, 4);
  Duel duel(player, foe);
  duel.playerAttack();
  duel.opponentTurn();
  EXPECT_EQ(foe.attacks, 0);
  EXPECT_EQ(player.hp, 10);
  EXPECT_TRUE(duel.isOver());
  EXPECT_TRUE(duel.playerWon());
}

TEST(TestDuel, playerCanLose) {
  StubFighter player(3, 1);
  StubFighter foe(10, 3);
  Duel duel(player, foe);
  duel.opponentTurn();
  EXPECT_TRUE(duel.isOver());
  EXPECT_FALSE(duel.playerWon());
}

TEST(TestDuel, finishedDuelIgnoresMoreAttacks) {
  StubFighter player(10, 5);
  StubFighter foe(5, 4);
  Duel duel(player, foe);
  duel.playerAttack();
  duel.playerAttack();
  EXPECT_EQ(player.attacks, 1);
  EXPECT_EQ(foe.hp, 0);
}
