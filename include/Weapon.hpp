#ifndef WEAPON_H
#define WEAPON_H

#include <string>
#include "Item.hpp"
#include "DamageType.hpp"

// A weapon is not "used" directly — in a duel the player attacks
// with it using the "attack <weapon>" command. use() just tells
// the player that.
class Weapon : public Item {
private:
    int damage;
    DamageType type;

public:
    Weapon(const std::string & name, const std::string & description,
           int damage, DamageType type);

    void use(Player & player, Room & room) override;

    int getDamage() const;
    DamageType getType() const;
};

#endif
