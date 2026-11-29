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

## Running the game

Run the commands from the project folder containing include, src, data and out.
A new game starts with Energy 100, Time 50 and Score 0. Enter a starting floor
and room, for example 4 2, then follow the displayed menu.

## Input tests

Run the complete winning route automatically:

```bash
./last_train < data/test_winning_route.txt > out/session_audit.txt
cat out/game_summary.txt
```

Expected result: VICTORY, Score 520/520, Energy 8 and Time 1.

The input files contain the same numbers and symbols entered at the keyboard.
To run another test, use its filename in place of test_winning_route.txt.

| Input file | Expected result |
|---|---|
| test_winning_route.txt | Fresh complete win: Score 520, Energy 8, Time 1 |
| test_load_and_board.txt | Load the supplied checkpoint and board: Score 520, Energy 8, Time 1 |
| test_invalid_input.txt | Reject invalid actions without fees, then quit: Score 0, Energy 100, Time 50 |
| test_timeout.txt | Mission ends at zero Time: Score 0, Energy 50, Time 0 |

The load-and-board test requires out/savegame.txt. The invalid-input and timeout
tests deliberately end without victory. Tests replace game_summary.txt, so run
the winning test last to leave the completed sample report.

## Checking determinism

Identical starting state and inputs should produce identical outputs.
Run the same winning input twice and compare the files:

```bash
./last_train < data/test_winning_route.txt > out/session_audit.txt
cp out/savegame.txt out/first_save.txt
cp out/game_summary.txt out/first_summary.txt
./last_train < data/test_winning_route.txt > out/repeat_audit.txt
cmp out/session_audit.txt out/repeat_audit.txt
cmp out/first_save.txt out/savegame.txt
cmp out/first_summary.txt out/game_summary.txt
```

No output from all three cmp commands means that the console logs, save files
and final reports match exactly.

## Saved output files

- out/savegame.txt contains the checkpoint at F5-R2 before boarding: Score 420,
  Energy 8 and Time 1. Boarding awards the final 100 points.
- out/game_summary.txt contains the final victory report: Score 520/520,
  Energy 8 and Time 1.
- out/session_audit.txt records the printed output and resource changes from
  the full winning run.
- The other audit and comparison files record the remaining tests and repeat run.