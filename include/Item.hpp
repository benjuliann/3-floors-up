#ifndef ITEM_H
# define ITEM_H

#include <string>

class Player;
class Room;

// Abstract base class for everything the player can pick up.
// Concrete types: Weapon, Potion, Torch, Key.
class Item {
    private:
        std::string name;
        std::string description;

    public:
    Item(const std::string & name, const std::string & description);
    virtual ~Item() = default;

    std::string getName() const;
    std::string getDescription() const;

    // What happens when the player uses this item in the given room.
    // Each subclass defines its own behaviour.
    virtual void use(Player & player, Room & room) = 0;

};

#endif
