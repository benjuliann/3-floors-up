#include "ArenaRoom.hpp"

ArenaRoom::ArenaRoom(const std::string& name, const std::string& description,
                     Duelist* duelist)
    : Room(name, description), duelist(duelist), defeated(false) {}

void ArenaRoom::onEnter(Player& player) {}

void ArenaRoom::markDefeated() { defeated = true; }

bool ArenaRoom::isDefeated() const { return defeated; }
