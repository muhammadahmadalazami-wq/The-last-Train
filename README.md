# The Last Train - Programming Fundamentals Project (Procedural / No Structs)

CS-1002: Programming Fundamentals (AI & DS)

A deterministic, text-based rescue game in C++17. Explore a 5-floor building (20 rooms), rescue the
injured passenger and the cat, find the clue digits (4, 2, 7) to open the cabinet for the Train Key,
and board the train in F5-R2 before Energy or Time reaches 0.

## Architecture Overview
- **No Structs / No OOP**: all state is kept in `int`, `char`, `bool` variables and (parallel) arrays:
  - `horizontalConn[5][3]` – connection between neighbouring rooms (`D`, `W`, `L`, `#`, `1` = Lift 1 shaft)
  - `roomEntities[5][4][5]` + `entityCounts[5][4]` – items left in each room
  - `inventory[10]` + `inventoryCount` – items the player carries
  - `objectives[16]` – true/false flags, indexed by the `OBJ_...` constants in `state.h`
- `include/` – headers (`config.h`, `state.h`, `level.h`, `simulator.h`, `physics.h`, `switches.h`, `logger.h`, `util.h`, `viewer_iface.h`)
- `src/core/` – implementation files (`main_core.cpp`, `level.cpp`, `simulator.cpp`, `physics.cpp`, `switches.cpp`, `logger.cpp`, `util.cpp`, `viewer_iface_core.cpp`)
- `data/` – `building.txt` (map), `initial-state.txt` (start values) and test input files
- `out/` – `savegame.txt`, `game_summary.txt`, `session_log.txt` and sample runs
- `docs/` – `Project_Diagram.jpg`, `Flowchart.png`, `ConsoleUI.png`

## Build (g++ C++17)
Run these commands from the project folder (the folder that contains `data/` and `out/`):
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
```
The code compiles with no warnings. CMake also works: `mkdir build && cd build && cmake .. && make`
(then run the program from the project folder, because file paths are relative).

## Run
```bash
./last_train          # Mac / Linux
last_train.exe        # Windows
```
1. Choose `1` (new game) or `2` (load `out/savegame.txt`).
2. For a new game, type the start floor and room, e.g. `4 2`.
3. Use the menu every turn:

| Key | Action | Example input |
|---|---|---|
| 1 | Move to a room joined to this one | `1` then `4 1` |
| 2 | Inspect the room (shows items, finds clue digits) | `2` |
| 3 | Collect an item by its symbol | `3` then `%` |
| 4 | Use an item by its symbol | `4` then `%` |
| 5 | Unlock the cabinet in F5-R1 | `5` then `427` |
| 6 / 7 | Show map / objectives (free) | `6` |
| 8 / 9 / 0 | Save / save and quit / quit | `9` |

The dashboard shows Energy, Time, Score, inventory and the exits of the current room.

## Test inputs and verifying deterministic output
Each file in `data/` is a full list of inputs. Feed it to the program with `<`:
```bash
./last_train < data/test_victory.txt        # full win, 520/520, ends with Energy 7, Time 2
./last_train < data/test_defeat.txt         # Time runs out -> defeat report
./last_train < data/test_invalid.txt        # wrong inputs, all rejected with no cost, then save
./last_train < data/test_save_part1.txt     # play half of the win and save
./last_train < data/test_load_part2.txt     # load the save and finish -> same 520 result
```
To prove determinism, run the same input twice and compare the files (no output = identical):
```bash
./last_train < data/test_victory.txt > run1.txt; cp out/game_summary.txt summary1.txt
./last_train < data/test_victory.txt > run2.txt; cp out/game_summary.txt summary2.txt
diff run1.txt run2.txt; diff summary1.txt summary2.txt     # Mac/Linux
fc run1.txt run2.txt                                       # Windows
```
There is no randomness and no clock time anywhere, so the same input always gives the same output.

## Rules used (from the project PDF)
- Costs: door/stairs −2E −1T, window −3E −2T, lift −4E −3T, inspect/pickup/use −1E −1T.
  Rejected actions cost nothing. Energy and Time are clamped to 0..100.
- Energy Pack (+25E, two in F1-R4), Emergency Toolkit (+15E) and Observation Token (+15T) are used at once when collected.
- Locked door F3-R1 ↔ F3-R2 needs the Master Key. F4-R2 ↔ F4-R3 is a solid wall.
- Lift 1 joins F1-R2/F1-R3 with F2-R2/F2-R3 (floor 1 ↔ floor 2 only).
- Lift 2 joins F2-R4, F4-R4 and F5-R4. It works normally after the fuse is installed in F3-R4 **and** the
  player carries the Lift Pass; before that, the Emergency Access Card gives 3 emergency trips.
- Clue digits are found with Inspect. The cabinet opens with code 427 only after all three are found;
  then collect the Train Key (`^`) and use it in F5-R2 (passenger and cat must be rescued first).
- The game ends on victory, or as soon as Energy or Time reaches 0. `out/game_summary.txt` is written then.
- Hint: floors 4 and 5 can only be reached by Lift 2, so starting on floor 4 or 5 is needed to win in time.
