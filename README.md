# The Last Train - Programming Fundamentals Project (Procedural / No Structs)

CS-1002: Programming Fundamentals (AI & DS)

**Team:** Maria Khan (26i0069) and Sidra Faiz (26i0078)

## Objective
Explore a 5-floor building (20 rooms), rescue the injured passenger and the
stranded cat, find the three clue digits to open the cabinet (code 427),
install the fuse, and prepare the train in F5-R2 before Energy or Time reaches 0.

## Architecture Overview
This project strictly follows primitive procedural programming concepts:
- **No Structs / No OOP**: All variables, game statuses, inventory, and building rooms are stored in primitive types (`int`, `char`, `bool`) and multi-dimensional parallel arrays.
- `include/`: Modular C++ header definitions (`config.h`, `state.h`, `level.h`, `simulator.h`, `physics.h`, `switches.h`, `logger.h`, `util.h`, `viewer_iface.h`).
- `src/core/`: Modular implementation files.
- `data/`: Building map (`building.txt`) and configuration (`initial-state.txt`).
- `out/`: Runtime save states (`savegame.txt`) and session summary reports (`game_summary.txt`).
- `docs/`: Diagrams and screenshots.

## Build Instructions (g++ C++17)
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
./last_train.exe
```
Run from the project root so the `./data` and `./out` paths work.

## How to Play
Enter the start floor (1-5) and room (1-4), then choose a command:

| Choice | Command | Input |
|---|---|---|
| 1 | Move | target floor, target room |
| 2 | Inspect room (finds clue digits) | none |
| 3 | Collect item | item symbol |
| 4 | Use item | item symbol |
| 5 | Unlock cabinet | code |
| 6 | Save game | none |
| 7 | Load game | none |
| 8 | Quit | none |

Item symbols: `<` Master Key, `)` Energy Pack, `\` Emergency Toolkit,
`*` Fuse, `(` Lift Pass, `%` Medical Kit, `$` Emergency Access Card,
`@` Cat Carrier, `&` Observation Token, `^` Train Key.

## Output Files
- `out/savegame.txt`: saved game state (menu choice 6)
- `out/game_summary.txt`: final report written when the game ends

## Run and Verify Determinism
The game uses no random values, so the same input always gives the same output.
Run these commands in PowerShell from the project root (after building):

```powershell
Get-Content data\test_input.txt | .\last_train.exe > out\run1_console.txt
Copy-Item out\game_summary.txt out\run1_summary.txt
Get-Content data\test_input.txt | .\last_train.exe > out\run2_console.txt
Copy-Item out\game_summary.txt out\run2_summary.txt
fc.exe out\run1_summary.txt out\run2_summary.txt
fc.exe out\run1_console.txt out\run2_console.txt
Get-FileHash out\run1_summary.txt, out\run2_summary.txt
```

Both `fc.exe` commands print "no differences encountered", and both
summary files have the same SHA256 hash. This shows identical resource
values (Energy, Time, Score) and identical summaries across repeated runs.
## Notes
- Run the game from the project root so `./data` and `./out` paths work.
- The `out/` folder must exist before running (save and summary files are written there).
- Invalid or rejected actions cost no Energy or Time.
- Emergency Access Card gives 3 emergency trips on Lift 2 before the fuse is installed.
- Starting Energy is 100 and starting Time is 100.