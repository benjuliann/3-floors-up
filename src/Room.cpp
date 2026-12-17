#include "Room.hpp"

#include <algorithm>
#include <cctype>
#include <memory>
#include <string>
#include <utility>

namespace {
/** @return true if a and b match, ignoring upper/lower case */
bool sameIgnoringCase(const std::string& a, const std::string& b) {
  return a.size() == b.size() &&
         std::equal(a.begin(), a.end(), b.begin(), [](char x, char y) {
           return std::tolower(static_cast<unsigned char>(x)) ==
                  std::tolower(static_cast<unsigned char>(y));
         });
}
}  // namespace

Room::Room(const std::string& name, const std::string& description)
    : name(name), description(description), locked(false) {}

Room::~Room() {}

std::string Room::getName() const { return name; }

std::string Room::describe() const {
  std::string text = name + ": " + description;
  if (!items.empty()) {
    text += "\nYou see:";
    for (const auto& item : items) {
      text += " " + item->getName();
    }
  }
  if (!npcs.empty()) {
    text += "\nPeople here: ";
    for (size_t i = 0; i < npcs.size(); ++i) {
      text += (i > 0 ? ", " : "") + npcs[i]->getName();
    }
  }
  if (!exits.empty()) {
    text += "\nExits:";
    for (const auto& exit : exits) {
      text += " " + exit.first;
    }
  }
  return text;
}

void Room::onEnter(Game&) {}

bool Room::light() { return false; }

void Room::connect(const std::string& direction, Room* room) {
  exits[direction] = room;
}

void Room::addItem(std::unique_ptr<Item> item) {
  if (item) {
    items.push_back(std::move(item));
  }
}

std::unique_ptr<Item> Room::removeItem(const std::string& name) {
  auto found = std::find_if(items.begin(), items.end(),
                            [&name](const std::unique_ptr<Item>& item) {
                              return item->getName() == name;
                            });
  if (found == items.end()) {
    return nullptr;
  }
  std::unique_ptr<Item> item = std::move(*found);
  items.erase(found);
  return item;
}

void Room::addNpc(std::unique_ptr<NPC> npc) {
  if (npc) {
    npcs.push_back(std::move(npc));
  }
}

NPC* Room::findNpc(const std::string& name) const {
  auto found = std::find_if(npcs.begin(), npcs.end(),
                            [&name](const std::unique_ptr<NPC>& npc) {
                              return sameIgnoringCase(npc->getName(), name);
                            });
  return found == npcs.end() ? nullptr : found->get();
}

bool Room::isLocked() const { return locked; }

Room* Room::getExit(const std::string& direction) const {
  auto found = exits.find(direction);
  return found == exits.end() ? nullptr : found->second;
}

bool Room::unlockExits() {
  bool unlockedAny = false;
  for (auto& exit : exits) {
    if (exit.second->isLocked()) {
      exit.second->unlock();
      unlockedAny = true;
    }
  }
  return unlockedAny;
}

void Room::lock() { locked = true; }

void Room::unlock() { locked = false; }
