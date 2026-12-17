#pragma once
#include "Command.hpp"

// talk <npc>  : speak to an NPC in the current room
class Talk : public Command {
public:
    std::string name() const override { return "talk"; }
    void execute(Game& game, const std::vector<std::string>& args,
                 std::ostream& out) override;
};
