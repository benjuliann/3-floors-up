/**
 * @file Inventory.hpp
 * @brief The items a player is carrying.
 */
#ifndef INVENTORY_HPP_INCLUDED
#define INVENTORY_HPP_INCLUDED

#include <memory>
#include <string>
#include <vector>

#include "Item.hpp"

/**
 * @class Inventory Inventory.hpp "Inventory.hpp"
 * @brief Holds up to MAX_ITEMS items and owns them.
 */
class Inventory {
 public:
  /** The most items that can be carried at once. */
  static const int MAX_ITEMS = 8;

  /**
   * @brief Adds an item.
   * @param item The item; ownership moves to the inventory when added
   * @return true if added, false if the inventory is full or item is null
   */
  bool add(std::unique_ptr<Item> item);

  /**
   * @brief Removes an item.
   * @param name The item's name
   * @return The item, or nullptr if it is not carried
   */
  std::unique_ptr<Item> remove(const std::string& name);

  /**
   * @brief Looks an item up without removing it.
   * @param name The item's name
   * @return The item, or nullptr if it is not carried
   */
  Item* find(const std::string& name) const;

  /** @return true if an item with this name is carried */
  bool has(const std::string& name) const;

  /** @return true if no more items can be added */
  bool isFull() const;

  /** @return The names of the carried items, separated by spaces */
  std::string list() const;

 private:
  std::vector<std::unique_ptr<Item>> items;
};

#endif  // INVENTORY_HPP_INCLUDED
