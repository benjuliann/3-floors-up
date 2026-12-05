/**
 * @file ArenaRoom.hpp
 * @brief A room where the player faces a duelist.
 */
#ifndef ARENAROOM_HPP_INCLUDED
#define ARENAROOM_HPP_INCLUDED

#include <string>

#include "Room.hpp"

class Duelist;
class Player;

/**
 * @class ArenaRoom ArenaRoom.hpp "ArenaRoom.hpp"
 * @brief Holds a duelist and remembers whether it has been defeated.
 */
class ArenaRoom : public Room {
 public:
  /**
   * @brief Creates an arena.
   * @param name The room's name
   * @param description What the player sees on looking around
   * @param duelist The duelist in the arena (not owned), or nullptr
   */
  ArenaRoom(const std::string& name, const std::string& description,
            Duelist* duelist = nullptr);

  /**
   * @brief Called when the player enters. Does nothing until duels exist.
   * @param player The player entering
   */
  void onEnter(Player& player) override;

  /** @brief Records that the duelist has been defeated. */
  void markDefeated();

  /** @return true if the duelist has been defeated */
  bool isDefeated() const;

 private:
  Duelist* duelist;
  bool defeated;
};

#endif  // ARENAROOM_HPP_INCLUDED
