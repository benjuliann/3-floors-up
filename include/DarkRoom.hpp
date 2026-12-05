/**
 * @file DarkRoom.hpp
 * @brief A room that cannot be seen into until it has been lit.
 */
#ifndef DARKROOM_HPP_INCLUDED
#define DARKROOM_HPP_INCLUDED

#include <memory>
#include <string>

#include "Room.hpp"

/**
 * @class DarkRoom DarkRoom.hpp "DarkRoom.hpp"
 * @brief While dark, the player can neither see nor take items. Lighting
 * the room (for example with a torch) reveals it.
 */
class DarkRoom : public Room {
 public:
  /**
   * @brief Creates a room that starts dark.
   * @param name The room's name
   * @param description What the player sees once the room is lit
   */
  DarkRoom(const std::string& name, const std::string& description);

  /** @return The room's description if lit, otherwise a dark message */
  std::string describe() const override;

  /**
   * @brief Lights the room.
   * @return true, since a dark room can always be lit
   */
  bool light() override;

  /**
   * @brief Takes an item out of the room.
   * @param name The item's name
   * @return The item, or nullptr if missing or if the room is still dark
   */
  std::unique_ptr<Item> removeItem(const std::string& name) override;

 private:
  bool lit;
};

#endif  // DARKROOM_HPP_INCLUDED
