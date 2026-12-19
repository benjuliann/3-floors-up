/**
 * @file ArenaRoom.cpp
 */
#include "ArenaRoom.hpp"

#include <memory>
#include <string>
#include <utility>

#include "Duelist.hpp"
#include "Game.hpp"

ArenaRoom::ArenaRoom(const std::string& name, const std::string& description,
                     std::unique_ptr<Duelist> duelist)
    : Room(name, description), duelist(duelist.get()) {
  addNpc(std::move(duelist));
}

void ArenaRoom::onEnter(Game& game) {
  if (!isDefeated()) {
    game.startDuel(*duelist);
  }
}

bool ArenaRoom::isDefeated() const {
  return duelist == nullptr || duelist->isDefeated();
}

