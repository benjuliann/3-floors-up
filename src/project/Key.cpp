#include <iostream>
#include "Key.hpp"
#include "Player.hpp"
#include "Room.hpp"

Key::Key(const std::string & name, const std::string & description)
    : Item(name, description) {}

void Key::use(Player & player, Room & room) {
    if (room.unlockExits()) {
        std::cout << "The " << getName() << " turns in the lock. "
                  << "A door is unlocked.\n";
    } else {
        std::cout << "The " << getName() << " doesn't unlock "
                  << "anything here.\n";
    }
}
