#ifndef INVENTORY_H
#define INVENTORY_H

#include <memory>
#include <string>
#include <vector>
#include "Item.hpp"

// The player's inventory. Owns its items (unique_ptr) and
// holds at most MAX_ITEMS of them.
//
// NOTE: the team design doc/diagram say 8 — set to 5 as decided.
// Change this one constant if the team settles on a different cap.
class Inventory {
private:
    std::vector<std::unique_ptr<Item>> items;
    static const int MAX_ITEMS = 5;

public:
    // Adds an item and takes ownership of it.
    // Returns false (and does not take the item) if the inventory is full.
    bool add(std::unique_ptr<Item> item);

    // Takes the named item out of the inventory and returns it,
    // or nullptr if the player doesn't have it. Used by the Drop command.
    std::unique_ptr<Item> remove(const std::string& name);

    // Returns a pointer to the named item without removing it,
    // or nullptr if the player doesn't have it.
    Item* find(const std::string& name) const;

    // Checks whether the player has the named item.
    bool has(const std::string& name) const;

    int size() const;
    bool isFull() const;
};

#endif
