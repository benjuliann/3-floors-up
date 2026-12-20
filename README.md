# CPSC2720 Major Project: Text Based Adventure Game
Last Updated: 2025-10-10 by Nicole Wilson [n.wilson@uleth.ca]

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
* c

### Hayden Davac
* Added the Duel class for turn based fights (you hit, then the duelist hits back), plus unit tests for it in TestDuel
* Made using a weapon equip it so you fight with it in duels, added getHp to Duelist so the HP can be shown, and made the player remember the previous room so flee can go back
* Made ArenaRoom start a duel when you walk in, added the Arena with Lettuce, and hooked duels into Game (startDuel, checkDuel, blocking other commands during a duel, losing a duel ends the game)
* Added attack and flee commands for duels, later merged with Talal's Attack and Flee
* Made drinking a potion heal you, and made NPC names ignore upper/lower case
* Renamed some Duel and Game stuff to match the class diagram and fixed a cpplint warning on the Duel constructor
* Wrote unit tests for the fighters and weapons (TestFighters) and the combat flow (TestCombatFlow)
* Merged dev/talal into feature/combat, and merged feature/combat into main

### Talal Habib
* c

### Benjamin Noel
* Added intro screen to Game class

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
