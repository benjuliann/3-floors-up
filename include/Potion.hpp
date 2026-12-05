#ifndef POTION_H
#define POTION_H

#include <string>
#include "Item.hpp"

// Drinking a potion heals the player by healAmount HP
// (Player::heal caps the result at max HP).
class Potion : public Item {
private:
    int healAmount;

public:
    Potion(const std::string & name, const std::string & description,
           int healAmount);

    void use(Player & player, Room & room) override;
};

#endif
