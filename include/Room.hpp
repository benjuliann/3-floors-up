/**
 * @file Room.hpp
 * @brief Abstract base class for every place the player can be.
 */
#ifndef ROOM_HPP_INCLUDED
#define ROOM_HPP_INCLUDED

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Item.hpp"
#include "NPC.hpp"

class Game;

/**
 * @class Room Room.hpp "Room.hpp"
 * @brief A location in the game world. Rooms are joined by named exits
 * (for example "north") and may hold items.
 */
class Room {
 public:
  /**
   * @brief Creates an unlocked room with no exits and no items.
   * @param name The room's name
   * @param description What the player sees on looking around
   */
  Room(const std::string& name, const std::string& description);

  Room(const Room&) = delete;
  Room& operator=(const Room&) = delete;

  /** @brief Destructor. Pure virtual so Room stays abstract. */
  virtual ~Room() = 0;

  /** @return The room's name */
  std::string getName() const;

  /**
   * @brief Describes the room: its description, items and exits.
   * @return The text shown when the player looks around
   */
  virtual std::string describe() const;

  /**
   * @brief Called after the player enters the room. Does nothing by
   * default; subclasses such as ArenaRoom react to the player arriving.
   * @param game The game being played
   */
  virtual void onEnter(Game& game);  // NOLINT

  /**
   * @brief Tries to light the room.
   * @return true if the room is now lit, false if it cannot be lit
   */
  virtual bool light();

  /**
   * @brief Joins this room to another through an exit.
   * @param direction The exit's name, e.g. "north"
   * @param room The room the exit leads to (not owned)
   */
  void connect(const std::string& direction, Room* room);

  /**
   * @brief Puts an item in the room.
   * @param item The item; the room takes ownership
   */
  virtual void addItem(std::unique_ptr<Item> item);

  /**
   * @brief Takes an item out of the room.
   * @param name The item's name
   * @return The item, or nullptr if there is no item with that name
   */
  virtual std::unique_ptr<Item> removeItem(const std::string& name);

  /** @brief Puts an NPC in the room. The room takes ownership. */
  void addNpc(std::unique_ptr<NPC> npc);

  /** @return The NPC with that name, or nullptr if there isn't one */
  NPC* findNpc(const std::string& name) const;

  /** @return true if this room is locked */
  bool isLocked() const;

  /**
   * @brief Finds the room through an exit.
   * @param direction The exit's name
   * @return The room, or nullptr if there is no such exit
   */
  Room* getExit(const std::string& direction) const;

  /**
   * @brief Unlocks every room connected to this one.
   * @return true if at least one room was unlocked
   */
  bool unlockExits();

  /**
   * @brief Locks this room.
   */
  void lock();

 private:
  void unlock();

  std::string name;
  std::string description;
  std::map<std::string, Room*> exits;
  std::vector<std::unique_ptr<Item>> items;
  std::vector<std::unique_ptr<NPC>> npcs;
  bool locked;
};

#endif  // ROOM_HPP_INCLUDED
