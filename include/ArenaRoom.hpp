/**
 * @file ArenaRoom.hpp
 * @brief A room where the player faces a duelist.
 */
#ifndef ARENAROOM_HPP_INCLUDED
#define ARENAROOM_HPP_INCLUDED

#include <memory>
#include <string>

#include "Room.hpp"

class Duelist;
class Game;

/**
 * @class ArenaRoom ArenaRoom.hpp "ArenaRoom.hpp"
 * @brief Holds a duelist who challenges the player on entry.
 */
class ArenaRoom : public Room {
 public:
  /**
   * @brief Creates an arena.
   * @param name The room's name
   * @param description What the player sees on looking around
   * @param duelist The duelist guarding the arena, or nullptr. The room
   * takes ownership and lists the duelist with the other people in it.
   */
  ArenaRoom(const std::string& name, const std::string& description,
            std::unique_ptr<Duelist> duelist = nullptr);

  /**
   * @brief Starts a duel if the duelist here is still standing.
   * @param game The game being played
   */
  void onEnter(Game& game) override;

  /** @return true if there is no duelist here or it has been beaten */
  bool isDefeated() const;

 private:
  Duelist* duelist;
};

#endif  // ARENAROOM_HPP_INCLUDED
