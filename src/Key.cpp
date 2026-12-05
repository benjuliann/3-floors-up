#include "Key.hpp"

#include "Room.hpp"

Key::Key(const std::string& name, const std::string& description)
    : Item(name, description) {}

void Key::use(Player& player, Room& room) { room.unlockExits(); }
