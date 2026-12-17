#pragma once
#include "Command.hpp"

// attack <npc> : challenge a Duelist (starts a duel)
// attack       : during a duel, strike your opponent
class Attack : public Command {
public:
    std::string name() const override { return "attack"; }
    void execute(Game& game, const std::vector<std::string>& args,
                 std::ostream& out) override;
};
