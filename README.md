# CPSC2720 Final Project Submission: 3 Floors Down

## How to Run:
* green Code button > Codespaces > Create codespace on main
* make
* ./play_game

## Tips:
* 'help' for instructions
* look, go, take, use are crucial
  
## Design Phase:
### James Baes
* Worked with Benjamin to create the Class Diagram for game World. (Types of rooms, and their attributes, methods and descriptions).
* Refined the Item and Character class diagrams, built the Commands class diagrams and worked out how the rooms, items, characters, and commands fit together.
* Planned the main methods for each class and made sure the design followed SOLID.
* Cleaned up and fixed parts of the diagrams so everything matched and made sense.
* Made the overview diagram showing how all the classes connect across the World, Items, Characters and Commands sections.
* Mapped out ownership and dependencies between groups so the whole design reads as one system.

### Hayden Davac
* Reviewed the Character and Commands class diagrams for inconsistencies.
* Wrote the Character descriptions in the Design document.

### Talal Habib
* Created the initial Item and Character class diagrams, later adjusted by James to fit the overall system.
* Wrote the Item descriptions in the Design document.

### Benjamin Noel
* Created the initial World class diagrams (Room and its subclasses), later adjusted by James to fit the overall system.
* Worked with James to create the Class Diagram for game World. (Types of rooms, and their attributes, methods and descriptions)
* Drew the world layout sketch (rooms, NPCs, duelists, item placement), used to connect the classes in overview diagram.
* Wrote World and Commands descriptions in the Design document

## Basic Implementation Phase:
### James Baes
* Implemented the Use and ViewInventory commands and the Torch, so the player can light the dark Armory and find the hammer
* Fixed the broken Inventory header and DarkRoom lighting so the full build works
* Cleaned up style and static-analysis errors so the pipeline passes

### Hayden Davac
* Implemented the game World: Room, Hall, DarkRoom and ArenaRoom.
* Implemented Items: Item, Inventory, Key, Torch, Weapon, Potion and DamageType.

### Talal Habib
* Implemented Items: Item, Inventory, Key, Torch, Weapon, Potion and DamageType.

### Benjamin Noel
* Added the Command base class, CommandParser.
* Implemented Commands: Move, Look, Take, Drop, Help
* Created the Game class (game loop) and adjusted main.cpp

## Full Implementation Phase:
### James Baes
* Built the character hierarchy (Character, Combatant, NPC, Villager, Duelist) and replaced the placeholder Player 
  with the full version (HP, equip, heal, attack).
* Added NPC support to Room (addNpc, findNpc, and NPCs listed in describe)

### Hayden Davac
* Added the Duel class for turn-based fights, and made duels start when the player enters an arena.
* Added weapon equipping through the Use command, tracking of the player's previous room, and duelist HP display.
* Made drinking a potion heal the player, and made NPC names case-insensitive.
* Refactored Duel and Game names to match the class diagram and fixed cpplint errors on the Duel constructor.
* Hooked duels into Game so other commands are blocked during a duel and losing ends the game.
* Added unit tests for duels, fighters, and combat flow (TestDuel, TestFighters, and TestCombatFlow).

### Talal Habib
* Updated the Take and Drop commands to move items between the room and the player's inventory, print a message if
  the item isn't found, and block them during a duel.
* Updated the Use command to find an item in the inventory, call its virtual use(), and remove it if consumed. Use is
  allowed during a duel, where it costs the player's turn.
* Implemented the Talk command: finds an NPC in the current room and calls talk(); prints a message if nobody by that
  name is there, and is blocked during a duel.
* Implemented the Attack command: starts a duel with the named Duelist, or takes an attack turn during one. Villagers
  refuse to fight.
* Implemented the Flee command: tries to escape a duel and gives the opponent a free turn on failure; outside a duel it
  says there is nothing to flee from.

### Benjamin Noel
* Added an intro screen to the Game class using ASCII, title, banner, storyline
* Added full map in proper timeline (Gate, Courtyard, Arena, DarkRoom) and connected the rooms.
* Created ASCII art for duels, items, and win/defeat screens.
* Updated the unit tests to match the full map.

Notes:

* The Makefile and .gitlab-ci.yml files are set up to run on Ubuntu.
* The .gitlab-ci.yml file uses the targets in the Makefile.
* These are the tools/commands/apps used:
  * Compiler: g++ (C++ 14)
  * Style Check: cpplint
  * Static Check: cppcheck
  * Coverage Check: gcov/lcov
  * Memory Check: valgrind
  * Unit Test: gtest 
  * Documentation: doxygen
* See the version report on the pipeline.

Certain assumptions have been made:
* One repo contains the files for one project.
* All unit testing files are found in <code>test/</code> including <code>main.cpp</code>.
* All header files for the project are found in <code>include/</code> and named <code>*.hpp</code>, every class must have a header file.
* All project source files for the project are named <code>*.cpp</code>.
  * Any needed source files that correspond to header files are found in <code>src/</code>.
  * There is a <code>main.cpp</code> found in <code>src/project/</code>.

## Path if you cannot wait
* Enter
* talk old man, take torch, use sword, go north
* talk villager, go up
* use sword, attack, attack, go east
* use torch, take hammer, go east
* use hammer, attack, attack, go east
* use torch, take fireblade, go east
* use fireblade, attack, attack, use key, go east
