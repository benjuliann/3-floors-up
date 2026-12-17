#include "Flee.hpp"
#include "Game.hpp"
#include "Duel.hpp"

void Flee::execute(Game& game, const std::vector<std::string>&,
                   std::ostream& out) {
    Duel* duel = game.getDuel();
    if (!duel) {
        out << "You're not in a duel. There's nothing to flee from.\n";
        return;
    }

    if (duel->tryFlee()) {
        out << "You slip away from the duel!\n";
        game.endDuel();
        return;
    }

    // Failed escape: opponent gets a free turn
    out << "You couldn't get away!\n";
    out << duel->opponentTurn();
    if (duel->isOver()) {
        out << duel->resultMessage();
        game.endDuel();
    }
}
