#ifndef TORCH_H
#define TORCH_H

#include <string>
#include "Item.hpp"

// Using a torch lights the current room, revealing items
// hidden in dark rooms (e.g. the Armory).
class Torch : public Item {
public:
    Torch(const std::string & name, const std::string & description);

    void use(Player & player, Room & room) override;
};

#endif
