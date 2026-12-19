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
#include "Screens.hpp"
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

/** Cuts through the gate and climbs to Arena 1 barehanded. */
const char* const TO_ARENA = "use sword\ngo north\ngo up\n";

/** Cuts through the gate, readies the sword, then climbs to Arena 1. */
const char* const ARMED_TO_ARENA = "use sword\ngo north\nuse sword\ngo up\n";

/** Lettuce (20 HP, weak to Slash) takes 16 per sword hit: two hits win. */
const char* const BEAT_LETTUCE = "attack\nattack\n";
}  // namespace

TEST(TestCombatFlow, enteringArenaStartsDuel) {
  std::string out = play(TO_ARENA);
  EXPECT_TRUE(contains(out, "Lettuce steps forward"));
}

TEST(TestCombatFlow, duelBlocksOtherCommands) {
  std::string out = play(std::string(TO_ARENA) + "go down\n");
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
  std::string out = play(std::string(ARMED_TO_ARENA) + BEAT_LETTUCE +
                         "go down\n");
  EXPECT_TRUE(contains(out, "with your sword"));
  EXPECT_TRUE(contains(out, "You defeated Lettuce!"));
  EXPECT_FALSE(contains(out, Screens::GAME_OVER));
}

TEST(TestCombatFlow, beatenDuelistDoesNotChallengeAgain) {
  std::string out = play(std::string(ARMED_TO_ARENA) + BEAT_LETTUCE +
                         "go down\ngo up\n");
  EXPECT_EQ(out.find("steps forward"), out.rfind("steps forward"));
}

TEST(TestCombatFlow, losingDuelEndsGame) {
  std::string commands = TO_ARENA;
  for (int i = 0; i < 10; ++i) {
    commands += "attack\n";
  }
  commands += "look\n";
  std::string out = play(commands);
  EXPECT_TRUE(contains(out, "You have been defeated."));
  EXPECT_TRUE(contains(out, Screens::GAME_OVER));
  EXPECT_FALSE(contains(out, "There's no one to fight here."));
}

TEST(TestCombatFlow, fleeCostsAHitAndReturnsToPreviousRoom) {
  std::string out = play(std::string(TO_ARENA) + "attack\nflee\nlook\n");
  EXPECT_TRUE(contains(out, "(Lettuce: 19 HP)"));
  EXPECT_TRUE(contains(out, "strikes as you turn to run. (You: 22 HP)"));
  size_t fled = out.find("You slip away");
  ASSERT_NE(fled, std::string::npos);
  EXPECT_TRUE(contains(out.substr(fled), "Courtyard"));
}

TEST(TestCombatFlow, fleeingCanStillGetYouKilled) {
  std::string commands = TO_ARENA;
  for (int i = 0; i < 7; ++i) {
    commands += "attack\n";
  }
  commands += "flee\nlook\n";
  std::string out = play(commands);
  EXPECT_TRUE(contains(out, Screens::GAME_OVER));
  EXPECT_FALSE(contains(out, "You slip away"));
}

TEST(TestCombatFlow, attackByNameChallengesAgain) {
  std::string out = play(std::string(TO_ARENA) +
                         "flee\ngo up\nflee\nattack nobody\n");
  EXPECT_TRUE(contains(out, "There is no one called 'nobody' here."));

  out = play(std::string(TO_ARENA) + "flee\ngo up\nflee\ngo up\nflee\n");
  EXPECT_TRUE(contains(out, "steps forward"));
}

TEST(TestCombatFlow, villagerIsNotLookingForAFight) {
  EXPECT_TRUE(contains(play("attack old man\n"),
                       "Old Man is not looking for a fight."));
}

TEST(TestCombatFlow, beatenDuelistCannotBeChallenged) {
  std::string out = play(std::string(ARMED_TO_ARENA) + BEAT_LETTUCE +
                         "attack lettuce\ntalk lettuce\n");
  EXPECT_TRUE(contains(out, "Lettuce has already been beaten."));
  EXPECT_TRUE(contains(out, "lies beaten"));
}

TEST(TestCombatFlow, talkToVillagerGivesGift) {
  std::string out = play("talk old man\ninventory\n");
  EXPECT_TRUE(contains(out, "Each one has a weakness."));
  EXPECT_TRUE(contains(out, "hands you the key"));
  EXPECT_TRUE(contains(out, "You are carrying: sword, key"));
}

TEST(TestCombatFlow, talkNeedsSomeoneThere) {
  EXPECT_TRUE(contains(play("talk\n"), "Talk to whom?"));
  EXPECT_TRUE(contains(play("talk ghost\n"),
                       "There is no one called 'ghost' here."));
}

TEST(TestCombatFlow, cannotTalkDuringDuel) {
  std::string out = play(std::string(TO_ARENA) + "talk lettuce\n");
  EXPECT_TRUE(contains(out, "You can't do that in the middle of a duel!"));
}

TEST(TestCombatFlow, potionHealsMidDuel) {
  testing::internal::CaptureStdout();
  std::string out = play("use sword\ngo north\ntalk villager\ngo up\n"
                         "attack\nuse potion\nuse potion\n");
  std::string printed = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(contains(out, "hands you the potion"));
  EXPECT_TRUE(contains(out, "(You: 26 HP)"));
  EXPECT_TRUE(contains(printed, "You drink the potion. (You: 30 HP)"));
  EXPECT_TRUE(contains(printed, "The potion is empty."));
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
