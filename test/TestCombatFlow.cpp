/**
 * @file TestCombatFlow.cpp
 * @brief Plays scripted games to check duels start, block other commands,
 * and end in a win, a loss, or a retreat.
 */
#include <memory>
#include <sstream>
#include <string>

#include "ArenaRoom.hpp"
#include "Duelist.hpp"
#include "Game.hpp"
#include "gtest/gtest.h"

namespace {
/** Runs the game on the given commands and returns everything it printed. */
std::string play(const std::string& commands) {
  std::istringstream in(commands);
  std::ostringstream out;
  Game game(in, out);
  game.run();
  return out.str();
}

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

/** Commands that fetch and equip the hammer, then walk into the arena. */
const char* const ARMED_TO_ARENA = "take torch\ngo north\ngo west\n"
"use torch\ntake hammer\nuse hammer\ngo east\ngo north\n";
}  // namespace

TEST(TestCombatFlow, enteringArenaStartsDuel) {
  std::string out = play("go north\ngo north\n");
  EXPECT_TRUE(contains(out, "Lettuce steps forward"));
}

TEST(TestCombatFlow, duelBlocksOtherCommands) {
  std::string out = play("go north\ngo north\ngo south\n");
  EXPECT_TRUE(contains(out, "You can't do that in the middle of a duel!"));
  EXPECT_FALSE(contains(out, "You defeated"));
}

TEST(TestCombatFlow, attackWithoutDuelDoesNothing) {
  EXPECT_TRUE(contains(play("attack\n"), "There's no one to fight here."));
}

TEST(TestCombatFlow, fleeWithoutDuelDoesNothing) {
  EXPECT_TRUE(contains(play("flee\n"), "There's nothing to flee from."));
}

TEST(TestCombatFlow, weaponWeaknessWinsDuel) {
  std::string out = play(std::string(ARMED_TO_ARENA) + "attack\ngo south\n");
  EXPECT_TRUE(contains(out, "with your hammer"));
  EXPECT_TRUE(contains(out, "You defeated Lettuce!"));
  EXPECT_FALSE(contains(out, "GAME OVER"));
}

TEST(TestCombatFlow, beatenDuelistDoesNotChallengeAgain) {
  std::string out = play(std::string(ARMED_TO_ARENA) +
                         "attack\ngo south\ngo north\n");
  EXPECT_EQ(out.find("steps forward"), out.rfind("steps forward"));
}

TEST(TestCombatFlow, losingDuelEndsGame) {
  std::string commands = "go north\ngo north\n";
  for (int i = 0; i < 10; ++i) {
    commands += "attack\n";
  }
  commands += "look\n";
  std::string out = play(commands);
  EXPECT_TRUE(contains(out, "You have been defeated. GAME OVER."));
  EXPECT_FALSE(contains(out, "There's no one to fight here."));
}

TEST(TestCombatFlow, fleeReturnsToPreviousRoom) {
  std::string out = play("go north\ngo north\nattack\nflee\nlook\n");
  EXPECT_TRUE(contains(out, "You flee back the way you came."));
  EXPECT_TRUE(contains(out, "(Lettuce: 18 HP)"));
  std::string afterFlee = out.substr(out.find("You flee"));
  EXPECT_TRUE(contains(afterFlee, "Courtyard"));
}

TEST(TestCombatFlow, arenaWithoutDuelistIsAlreadyClear) {
  ArenaRoom empty("Pit", "An empty pit.");
  EXPECT_TRUE(empty.isDefeated());

  ArenaRoom guarded("Ring", "A ring.",
                    std::make_unique<Duelist>("Rocky", "A rock.", 5, 1,
                                              DamageType::Blunt));
  EXPECT_FALSE(guarded.isDefeated());
  EXPECT_NE(guarded.findNpc("Rocky"), nullptr);
}
