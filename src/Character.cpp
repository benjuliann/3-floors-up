#include "Character.hpp"

Character::Character(const std::string& name, const std::string& description)
    : name(name), description(description) {}

Character::~Character() = default;  

std::string Character::getName() const { return name; }
std::string Character::getDescription() const { return description; }