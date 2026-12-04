/**
 * @file Hall.hpp
 * @brief A plain room with no special behaviour.
 */
#ifndef HALL_HPP_INCLUDED
#define HALL_HPP_INCLUDED

#include <string>

#include "Room.hpp"

/**
 * @class Hall Hall.hpp "Hall.hpp"
 * @brief An ordinary room. Used to join other rooms together.
 */
class Hall : public Room {
 public:
  /**
   * @brief Creates a hall.
   * @param name The hall's name
   * @param description What the player sees on looking around
   */
  Hall(const std::string& name, const std::string& description);
};

#endif  // HALL_HPP_INCLUDED
