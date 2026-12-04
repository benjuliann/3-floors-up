#include "Torch.hpp"

#include "Room.hpp"

Torch::Torch(const std::string& name, const std::string& description)
    : Item(name, description) {}

void Torch::use(Player& player, Room& room) { room.light(); }
