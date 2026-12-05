#include <iostream>
#include "Torch.hpp"
#include "Player.hpp"
#include "Room.hpp"

Torch::Torch(const std::string & name, const std::string & description)
    : Item(name, description) {}

void Torch::use(Player & player, Room & room) {
    if (room.light()) {
        std::cout << "The " << getName() << " flares to life. "
                  << "The room is lit now.\n";
    } else {
        std::cout << "The room is already lit.\n";
    }
}
