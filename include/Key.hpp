#ifndef KEY_H
#define KEY_H

#include <string>
#include "Item.hpp"

// Using a key unlocks the locked door(s) leading out of
// the current room.
class Key : public Item {
public:
    Key(const std::string & name, const std::string & description);

    void use(Player & player, Room & room) override;
};

#endif
