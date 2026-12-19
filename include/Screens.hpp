/**
 * @file Screens.hpp
 * @brief ASCII art for the end-of-duel and end-of-game screens.
 */
#ifndef SCREENS_HPP_INCLUDED
#define SCREENS_HPP_INCLUDED

#include <string>

namespace Screens {

const char* const LETTUCE_DEFEATED = R"ART(
+----------------------------------------------------------+
|  .-----------------.                                     |
|  | FLOOR 1 CLEARED |                                     |
|  '-----------------'                                     |
|                   '  ,   \        ,  '                   |
|                  ,.-@@@|  \    |@@@-.,                   |
|                 (@(((((|   \   |)))))@)                  |
|                 (@(((((|       |)))))@)                  |
|                  '-@@@@|       |@@@@-'                   |
|                ~~~~~~~~~~~~~~~~~~~~~~~~~                 |                                                     |
|   Lettuce sliced and diced. Head east to the next room!  |
|                                                          |
+----------------------------------------------------------+
)ART";

const char* const ROCKY_DEFEATED = R"ART(
+----------------------------------------------------------+
|  .-----------------.                                     |
|  | FLOOR 2 CLEARED |                                     |
|  '-----------------'                                     |
|                   .  '   *   '  .                        |
|                  ___    _/\    ___                       |
|                 /   \  /   \  /   \_                     |
|                 |____\ \___/  |_____\                    |
|                  , .  ' ,   .  , '  .                    |
|                 ~~~~~~~~~~~~~~~~~~~~~~~                  |
| Rocky is smashed to pebbles. Head east to the next room! |
|                                                          |
+----------------------------------------------------------+
)ART";

const char* const ICE_MAN_DEFEATED = R"ART(
+----------------------------------------------------------+
|  .-----------------.                                     |
|  | FLOOR 3 CLEARED |                                     |
|  '-----------------'                                     |
|                        '  ~   ~  '                       |
|                         .-------.                        |
|                        /       /|                        |
|                       +-------+ |                        |
|                     ~~|  ' .  |/~~~                      |
|                    ~~~~~~~~~~~~~~~~~~~                   |
|   Ice Man melts into a puddle. The golden door awaits!   |
|                                                          |
+----------------------------------------------------------+
)ART";

const char* const GAME_OVER = R"ART(
+----------------------------------------------------------+
|  .-----------------.                                     |
|  | G A M E O V E R |                                     |
|  '-----------------'                                     |
|                        .-----.                           |
|                       /       \                          |
|                      |  R.I.P  |                         |
|                      |         |                         |
|                      |         |                         |
|                      |_________|                         |
|                                                          |
|        The tower claims another challenger (-_-')        |
|                                                          |
+----------------------------------------------------------+
)ART";

const char* const YOU_WIN = R"ART(
+----------------------------------------------------------+
|                                            *  \(ò_ó)/  * |
|  __   _____  _   _  __      _____ _  _ _         |       |
|  \ \ / / _ \| | | | \ \    / /_ _| \| | |       / \      |
|   \ V / (_) | |_| |  \ \/\/ / | || .` |_|    _   _   _   |
|    |_| \___/ \___/    \_/\_/ |___|_|\_(_)   ║═║═║═║═║═║  |
|                                             ║    _    ║  |
|    The tower is free, and the               ║   | |   ║  |
|    kingdom is saved!                        ║         ║  |
|                                             ║    _    ║  |
|       `        .        `                   ║   | |   ║  |
|   .      ,        .      ,                  ║===|_|===║  |
+----------------------------------------------------------+
)ART";

/** @return The victory screen for a duelist, or "" if it has none. */
inline std::string victoryFor(const std::string& duelistName) {
  if (duelistName == "Lettuce") return LETTUCE_DEFEATED;
  if (duelistName == "Rocky") return ROCKY_DEFEATED;
  if (duelistName == "Ice Man") return ICE_MAN_DEFEATED;
  return "";
}

}  // namespace Screens

#endif  