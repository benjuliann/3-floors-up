#pragma once
#include "Command.hpp"

// flee : try to escape the current duel
class Flee : public Command {
public:
    std::string name() const override { return "flee"; }
    void execute(Game& game, const std::vector<std::string>& args,
                 std::ostream& out) override;
};
