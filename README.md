# The Last Train - Programming Fundamentals Project (Procedural / No Structs)

CS-1002: Programming Fundamentals (AI & DS)

## Architecture Overview
This project strictly follows primitive procedural programming concepts:
- **No Structs / No OOP**: All variables, game statuses, inventory, and building rooms are stored in primitive types (`int`, `char`, `bool`) and multi-dimensional parallel arrays.
- `include/`: Modular C++ header definitions (`config.h`, `state.h`, `level.h`, `simulator.h`, `physics.h`, `switches.h`, `logger.h`, `util.h`, `viewer_iface.h`).
- `src/core/`: Modular implementation files.
- `data/`: Building map (`building.txt`) and configuration (`initial-state.txt`).
- `out/`: Runtime save states (`savegame.txt`) and session summary reports (`game_summary.txt`).
- `docs/`: Blueprint diagrams (`Project_Diagram.jpg`) and documentation.

## Build Instructions (g++ C++17)
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
./last_train

```
## About the Game
# The Last Train - Programming Fundamentals Project (Procedural / No Structs)

CS-1002: Programming Fundamentals (AI & DS)

## Architecture Overview
This project strictly follows primitive procedural programming concepts:
- **No Structs / No OOP**: All variables, game statuses, inventory, and building rooms are stored in primitive types (`int`, `char`, `bool`) and multi-dimensional parallel arrays.
- `include/`: Modular C++ header definitions (`config.h`, `state.h`, `level.h`, `simulator.h`, `physics.h`, `switches.h`, `logger.h`, `util.h`, `viewer_iface.h`).
- `src/core/`: Modular implementation files.
- `data/`: Building map (`building.txt`) and configuration (`initial-state.txt`).
- `out/`: Runtime save states (`savegame.txt`) and session summary reports (`game_summary.txt`).
- `docs/`: Blueprint diagrams (`Project_Diagram.jpg`) and documentation.

## Build Instructions (g++ C++17)
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
./last_train
```

## About the Game
# The Last Train - Programming Fundamentals Project (Procedural / No Structs)

CS-1002: Programming Fundamentals (AI & DS)

## Architecture Overview
This project strictly follows primitive procedural programming concepts:
- **No Structs / No OOP**: All variables, game statuses, inventory, and building rooms are stored in primitive types (`int`, `char`, `bool`) and multi-dimensional parallel arrays.
- `include/`: Modular C++ header definitions (`config.h`, `state.h`, `level.h`, `simulator.h`, `physics.h`, `switches.h`, `logger.h`, `util.h`, `viewer_iface.h`).
- `src/core/`: Modular implementation files.
- `data/`: Building map (`building.txt`) and configuration (`initial-state.txt`).
- `out/`: Runtime save states (`savegame.txt`) and session summary reports (`game_summary.txt`).
- `docs/`: Blueprint diagrams (`Project_Diagram.jpg`) and documentation.

## Build Instructions (g++ C++17)
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
./last_train
```

## About the Game
# The Last Train - Programming Fundamentals Project (Procedural / No Structs)

CS-1002: Programming Fundamentals (AI & DS)

## Architecture Overview
This project strictly follows primitive procedural programming concepts:
- **No Structs / No OOP**: All variables, game statuses, inventory, and building rooms are stored in primitive types (`int`, `char`, `bool`) and multi-dimensional parallel arrays.
- `include/`: Modular C++ header definitions (`config.h`, `state.h`, `level.h`, `simulator.h`, `physics.h`, `switches.h`, `logger.h`, `util.h`, `viewer_iface.h`).
- `src/core/`: Modular implementation files.
- `data/`: Building map (`building.txt`) and configuration (`initial-state.txt`).
- `out/`: Runtime save states (`savegame.txt`) and session summary reports (`game_summary.txt`).
- `docs/`: Blueprint diagrams (`Project_Diagram.jpg`) and documentation.
- **Dynamic memory**: the command input buffer in `runSimulation` is allocated with `new` and freed with `delete[]`.
- **Reachability check**: at startup, `validateStartingRoom` checks that the train room (F5-R2) can be reached from the chosen starting room.

## Build Instructions (g++ C++17)
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
./last_train
```

## About the Game
The Last Train is a game where you type commands and take turns to solve puzzles and escape. Every move uses up Energy and Time, so you need to plan your route before you act. The game shows a simple map of a building with 5 floors and 4 rooms on each floor, 20 rooms in total. Rooms are named like F3-R2, which means floor 3, room 2. Your goal is to reach the escape train in F5-R2, on the top floor.

You pick the room you start in. You begin with full Energy (100) and Time (50). If either reaches zero, you lose. Your score starts at zero, and your backpack can carry up to 10 items.

## Rules and Costs
- Door or stairs: 2 Energy and 1 Time
- Window: 3 Energy and 2 Time
- Lift 1 or Lift 2: 4 Energy and 3 Time
- Inspect, collect or use an item: 1 Energy and 1 Time
- Invalid or refused actions cost nothing.

Stairs connect F1-R1 with F2-R1, F2-R1 with F3-R1, and F4-R1 with F5-R1. Lift 1 goes between floors 1 and 2 and always works. Lift 2 goes to floors 2, 4 and 5, and it is the only way to reach floors 4 and 5. It has no power at the start. The door between F3-R1 and F3-R2 is locked and needs the Master Key. There is a wall between F4-R2 and F4-R3.

## Mission
1. Get the Master Key (<) from F1-R2 (+10). It unlocks the door on floor 3.
2. Inspect F3-R2 to find clue digit 4 (+10), and pick up the Fuse (*).
3. In F3-R4, pick up the Lift Pass (+20) and use the Fuse at the Control Panel (+20). With both, Lift 2 has power. The Emergency Access Card ($) in F4-R2 also lets you ride Lift 2 three times without power.
4. Take Lift 2 to floor 4 and inspect F4-R3 for clue digit 2 (+10).
5. On floor 5, inspect F5-R1 for clue digit 7 (+10). The cabinet (^) is in the same room.
6. Open the cabinet with the code 427 (+30) to get the Train Key (+10). You must find all three clues first.
7. Use the Train Key in F5-R2 to prepare the train (+100) and win.

Optional: use the Medical Kit (%, F4-R2) to help the injured passenger in F4-R1 (+100), and the Cat Carrier (@, F5-R3) to save the cat in F3-R3 (+100). Doing both and winning gives a 100 point bonus.

Useful items: the Energy Pack gives 25 Energy, the Emergency Toolkit gives 15 Energy, and the Observation Token gives 15 Time.

## Commands
- move F R (example: move 3 4) moves to floor F, room R if it is directly connected
- inspect looks around the room for clue digits
- collect S (example: collect <) picks up the item with symbol S
- use S (example: use *) uses an item
- unlock 427 opens the cabinet in F5-R1
- save and load save or load the game from out/savegame.txt
- quit ends the game

## Testing
A full winning playthrough is in data/test_win.txt. Run it with:

    ./last_train < data/test_win.txt

Running it twice gives exactly the same output, which shows the game is deterministic.

## Output Files
- out/game_summary.txt: the result (won or lost), final score, remaining Energy and Time, and the objectives checklist.
- out/savegame.txt: the full game state, including your position, backpack, objectives and each room's contents.
