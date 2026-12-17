#include "Talk.hpp"
#include "Game.hpp"
#include "Room.hpp"
#include "NPC.hpp"

void Talk::execute(Game& game, const std::vector<std::string>& args,
                   std::ostream& out) {
    if (args.empty()) {
        out << "Talk to whom? (usage: talk <name>)\n";
        return;
    }
    if (game.getDuel()) {
        out << "You can't chat in the middle of a duel!\n";
        return;
    }

    NPC* npc = game.getCurrentRoom().findNpc(args[0]);
    if (!npc) {
        out << "There is no one called '" << args[0] << "' here.\n";
        return;
    }

    // Villager and Duelist each override talk(), so no type checks needed (LSP)
    out << npc->getName() << ": " << npc->talk() << "\n";
}
