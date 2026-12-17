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
  EXPECT_FALSE(duel.challengerWon());
}

TEST(TestDuel, roundTradesBlows) {
  StubFighter player(10, 3);
  StubFighter foe(10, 2);
  Duel duel(player, foe);
  duel.playRound();
  EXPECT_EQ(foe.hp, 7);
  EXPECT_EQ(player.hp, 8);
  EXPECT_FALSE(duel.isOver());
}

TEST(TestDuel, defeatedOpponentDoesNotStrikeBack) {
  StubFighter player(10, 5);
  StubFighter foe(5, 4);
  Duel duel(player, foe);
  duel.playRound();
  EXPECT_EQ(foe.attacks, 0);
  EXPECT_EQ(player.hp, 10);
  EXPECT_TRUE(duel.isOver());
  EXPECT_TRUE(duel.challengerWon());
}

TEST(TestDuel, challengerCanLose) {
  StubFighter player(3, 1);
  StubFighter foe(10, 3);
  Duel duel(player, foe);
  duel.playRound();
  EXPECT_TRUE(duel.isOver());
  EXPECT_FALSE(duel.challengerWon());
}

TEST(TestDuel, finishedDuelIgnoresMoreRounds) {
  StubFighter player(10, 5);
  StubFighter foe(5, 4);
  Duel duel(player, foe);
  duel.playRound();
  duel.playRound();
  EXPECT_EQ(player.attacks, 1);
  EXPECT_EQ(foe.hp, 0);
}
