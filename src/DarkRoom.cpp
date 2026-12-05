#include "DarkRoom.hpp"

#include <utility>

DarkRoom::DarkRoom(const std::string& name, const std::string& description)
    : Room(name, description), lit(false) {}

std::string DarkRoom::describe() const {
  if (!lit) {
    return "It is too dark to see anything.";
  }
  return Room::describe();
}

bool DarkRoom::light() {
  lit = true;
  return lit;
}

std::unique_ptr<Item> DarkRoom::removeItem(const std::string& name) {
  if (!lit) {
    return nullptr;
  }
  return Room::removeItem(name);
}
