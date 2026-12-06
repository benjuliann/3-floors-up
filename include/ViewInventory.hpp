/**
 * @file ViewInventory.hpp
 * @brief Command that lists what the player is carrying.
 */
#ifndef VIEWINVENTORY_HPP_INCLUDED
#define VIEWINVENTORY_HPP_INCLUDED

#include <string>
#include <vector>

#include "Command.hpp"

/**
 * @class ViewInventory
 * @brief "inventory" / "inv" / "i": prints the items in the player's bag.
 */
class ViewInventory : public Command {
 public:
  /**
   * @brief Prints each carried item, or a message if the bag is empty.
   * @param game the game being played.
   * @param args ignored; the command takes no arguments.
   */
  void execute(Game& game, const std::vector<std::string>& args) override;

  /**
   * @brief Checking your bag mid-fight is allowed.
   * @return true.
   */
  bool allowedInDuel() const override;
};

#endif  // VIEWINVENTORY_HPP_INCLUDED
