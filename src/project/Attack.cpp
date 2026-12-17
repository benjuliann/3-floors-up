#include "Attack.hpp"
#include "Game.hpp"
#include "Room.hpp"
#include "NPC.hpp"
#include "Duelist.hpp"
#include "Duel.hpp"

void Attack::execute(Game& game, const std::vector<std::string>& args,
                     std::ostream& out) {
    // Case 1: already dueling -> take a turn
    if (Duel* duel = game.getDuel()) {
        out << duel->playerAttack();          // returns a text log of the round
        if (duel->isOver()) {
            out << duel->resultMessage();
            game.endDuel();
        }
        return;
    }

    // Case 2: start a new duel
    if (args.empty()) {
        out << "Attack whom? (usage: attack <name>)\n";
        return;
    }

    NPC* npc = game.getCurrentRoom().findNpc(args[0]);
    if (!npc) {
        out << "There is no one called '" << args[0] << "' here.\n";
        return;
    }

    // Only Duelists can fight; Villagers just talk (ISP)
    Duelist* foe = dynamic_cast<Duelist*>(npc);
    if (!foe) {
        out << npc->getName() << " is not looking for a fight.\n";
        return;
    }

    game.startDuel(game.getPlayer(), *foe);
    out << "You challenge " << foe->getName() << " to a duel!\n";
}
