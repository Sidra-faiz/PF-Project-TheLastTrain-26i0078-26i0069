#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include<iostream>
using namespace std;

// Modular simulation loop using primitive variables
bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]) {

    if (energy <= 0 || time <= 0)
    {
        return true;
    }
    if (objectives[OBJ_MISSION_WON])//Check karta hai ke mission complete hua ya nahi.
    {
        return true;
    }
    return false;
}
bool handleInspectCommand(int currentFloor, int currentRoom,
int& energy, int& time,
const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int entityCount,
bool objectives[NUM_OBJECTIVES], int& score){
if (currentFloor < 1 || currentFloor > NUM_FLOORS ||
    currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR)
{
    cout << "Invalid room." << endl;
    return false;
}


applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);

renderRoomDetails(currentFloor, currentRoom, roomEntities, entityCount);

for (int i = 0; i < entityCount; i++)
{
char item = roomEntities[currentFloor - 1][currentRoom - 1][i];

if (item == ENT_CLUE_4 && objectives[OBJ_CLUE_4] == false)
{
objectives[OBJ_CLUE_4] = true;
applyScoreDelta(score, SCORE_CLUE_FOUND);
}

if (item == ENT_CLUE_2 && objectives[OBJ_CLUE_2] == false)
{
objectives[OBJ_CLUE_2] = true;
applyScoreDelta(score, SCORE_CLUE_FOUND);
}

if (item == ENT_CLUE_7 && objectives[OBJ_CLUE_7] == false)
{
objectives[OBJ_CLUE_7] = true;
applyScoreDelta(score, SCORE_CLUE_FOUND);
}
}

return true;
}
bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
bool objectives[NUM_OBJECTIVES], int& score,
char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int& entityCount)
{
    (void)roomEntities;
(void)entityCount;
    if (objectives[OBJ_CABINET_UNLOCKED])
{
    cout << "Cabinet is already unlocked." << endl;
    return false;
}
if (currentFloor != 5 || currentRoom != 1)
{
     cout << "The cabinet is only in F5-R1." << endl;

return false;
}

if (!stringEquals(code, "427"))
{
 cout << "Wrong code." << endl;
return false;
}

if (objectives[OBJ_CLUE_4] == false ||
objectives[OBJ_CLUE_2] == false ||
objectives[OBJ_CLUE_7] == false)
{
  cout << "Find all three clue digits first." << endl;
return false;
}

objectives[OBJ_CABINET_UNLOCKED] = true;
applyScoreDelta(score, SCORE_CABINET_UNLOCK);

objectives[OBJ_TRAIN_KEY] = true;
applyScoreDelta(score, SCORE_TRAIN_KEY);
cout << "Cabinet unlocked. You got the Train Key." << endl;
return true;
}


bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
int& energy, int& time, int& score,
char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int& entityCount,
char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
bool objectives[NUM_OBJECTIVES])
{
if (currentFloor < 1 || currentFloor > NUM_FLOORS)
{
cout << "Invalid room." << endl;
return false;
}

if (currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR)
{
cout << "Invalid room." << endl;
return false;
}

int idx = -1;

for (int i = 0; i < entityCount; i++)
{
if (roomEntities[currentFloor - 1][currentRoom - 1][i] == itemSymbol)
{
idx = i;
break;
}
}

if (idx == -1)
{
cout << "Item not found in this room." << endl;
return false;
}

char item = itemSymbol;

if (item == ENT_CLUE_4 || item == ENT_CLUE_2 || item == ENT_CLUE_7 ||
item == ENT_CABINET_TRAIN_KEY || item == ENT_PASSENGER ||
item == ENT_CAT || item == ENT_CONTROL_PANEL)
{
cout << "This cannot be picked up." << endl;
return false;
}

bool goesToInventory = (item == ENT_MASTER_KEY || item == ENT_FUSE ||
item == ENT_LIFT_PASS || item == ENT_MEDICAL_KIT ||
item == ENT_EMERGENCY_CARD || item == ENT_CAT_CARRIER);

if (goesToInventory && inventoryCount >= MAX_INVENTORY_CAPACITY)
{
cout << "Inventory is full." << endl;
return false;
}

applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);

if (item == ENT_ENERGY_PACK)
{
applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);
}
else if (item == ENT_EMERGENCY_TOOLKIT)
{
applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
}
else if (item == ENT_OBSERVATION_TOKEN)
{
applyResourceDelta(energy, time, 0, BONUS_OBSERVATION_TOKEN);
}
else if (item == ENT_MASTER_KEY)
{
inventory[inventoryCount] = item;
inventoryCount++;
objectives[OBJ_MASTER_KEY] = true;
applyScoreDelta(score, SCORE_KEY_COLLECT);
}
else if (item == ENT_FUSE)
{
inventory[inventoryCount] = item;
inventoryCount++;
objectives[OBJ_FUSE_COLLECTED] = true;
}
else if (item == ENT_LIFT_PASS)
{
inventory[inventoryCount] = item;
inventoryCount++;
objectives[OBJ_LIFT_PASS] = true;
applyScoreDelta(score, SCORE_LIFT_PASS);
}
else if (item == ENT_MEDICAL_KIT || item == ENT_EMERGENCY_CARD)
{
inventory[inventoryCount] = item;
inventoryCount++;
}
else if (item == ENT_CAT_CARRIER)
{
inventory[inventoryCount] = item;
inventoryCount++;
objectives[OBJ_CAT_CARRIER] = true;
}

for (int i = idx; i < entityCount - 1; i++)
{
roomEntities[currentFloor - 1][currentRoom - 1][i] =
roomEntities[currentFloor - 1][currentRoom - 1][i + 1];
}

roomEntities[currentFloor - 1][currentRoom - 1][entityCount - 1] = ENT_NONE;
entityCount--;

return true;
}

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
int& energy, int& time, int& score,
char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
bool objectives[NUM_OBJECTIVES])
{
if (currentFloor < 1 || currentFloor > NUM_FLOORS)
{
cout << "Invalid room." << endl;
return false;
}

if (currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR)
{
cout << "Invalid room." << endl;
return false;
}

if (itemSymbol != ENT_MEDICAL_KIT &&
itemSymbol != ENT_CAT_CARRIER &&
itemSymbol != ENT_FUSE &&
itemSymbol != ENT_CABINET_TRAIN_KEY)
{
cout << "This item cannot be used." << endl;
return false;
}

int idx = -1;

if (itemSymbol != ENT_CABINET_TRAIN_KEY)
{
for (int i = 0; i < inventoryCount; i++)
{
if (inventory[i] == itemSymbol)
{
idx = i;
break;
}
}

if (idx == -1)
{
cout << "You do not have that item." << endl;
return false;
}
}
else
{
if (!objectives[OBJ_TRAIN_KEY])
{
cout << "You do not have the Train Key." << endl;
return false;
}
}

if (itemSymbol == ENT_MEDICAL_KIT)
{
if (currentFloor != 4 || currentRoom != 1)
{
cout << "You must use the Medical Kit in F4-R1." << endl;
return false;
}

if (objectives[OBJ_PASSENGER_RESCUED])
{
cout << "Passenger already rescued." << endl;
return false;
}

applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
objectives[OBJ_PASSENGER_RESCUED] = true;
applyScoreDelta(score, SCORE_RESCUE_PASSENGER);
cout << "Passenger rescued." << endl;
}
else if (itemSymbol == ENT_CAT_CARRIER)
{
if (currentFloor != 3 || currentRoom != 3)
{
cout << "You must use the Cat Carrier in F3-R3." << endl;
return false;
}

if (objectives[OBJ_CAT_SECURED])
{
cout << "Cat already secured." << endl;
return false;
}

applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
objectives[OBJ_CAT_SECURED] = true;
applyScoreDelta(score, SCORE_SECURE_CAT);
cout << "Cat secured." << endl;
}
else if (itemSymbol == ENT_FUSE)
{
if (currentFloor != 3 || currentRoom != 4)
{
cout << "You must install the Fuse in F3-R4." << endl;
return false;
}

if (objectives[OBJ_FUSE_INSTALLED])
{
cout << "Fuse already installed." << endl;
return false;
}

applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
objectives[OBJ_FUSE_INSTALLED] = true;
applyScoreDelta(score, SCORE_INSTALL_FUSE);

if (objectives[OBJ_LIFT_PASS])
{
objectives[OBJ_LIFT2_ACTIVE] = true;
}

cout << "Fuse installed." << endl;
}
else if (itemSymbol == ENT_CABINET_TRAIN_KEY)
{
if (currentFloor != 5 || currentRoom != 2)
{
cout << "You must prepare the train in F5-R2." << endl;
return false;
}

if (objectives[OBJ_TRAIN_PREPARED])
{
cout << "Train already prepared." << endl;
return false;
}

if (!objectives[OBJ_PASSENGER_RESCUED] ||
!objectives[OBJ_CAT_SECURED])
{
cout << "Rescue the passenger and cat first." << endl;
return false;
}

applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
objectives[OBJ_TRAIN_PREPARED] = true;
applyScoreDelta(score, SCORE_PREPARE_TRAIN);
objectives[OBJ_MISSION_WON] = true;
applyScoreDelta(score, SCORE_MISSION_VICTORY);
cout << "Train prepared. Mission won!" << endl;
return true;
}

if (itemSymbol != ENT_CABINET_TRAIN_KEY)
{
for (int i = idx; i < inventoryCount - 1; i++)
{
inventory[i] = inventory[i + 1];
}

inventory[inventoryCount - 1] = ENT_NONE;
inventoryCount--;
}

return true;
}
bool handleMoveCommand(int targetFloor, int targetRoom,
int& currentFloor, int& currentRoom,
int& energy, int& time,
const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
int& emergencyTripsLeft, bool lift2Operational)
{
if (targetFloor < 1 || targetFloor > NUM_FLOORS ||
targetRoom < 1 || targetRoom > ROOMS_PER_FLOOR)
{
cout << "Invalid room." << endl;
return false;
}

if (targetFloor == currentFloor && targetRoom == currentRoom)
{
cout << "You are already in this room." << endl;
return false;
}

if (targetFloor == currentFloor)
{
int diff = targetRoom - currentRoom;

if (diff == 1 || diff == -1)
{
int smaller = (targetRoom < currentRoom) ? targetRoom : currentRoom;
char conn = horizontalConn[currentFloor - 1][smaller - 1];

if (conn == CONN_DOOR)
{
applyResourceDelta(energy, time, COST_MOVE_ORDINARY_ENERGY, COST_MOVE_ORDINARY_TIME);
currentRoom = targetRoom;
return true;
}
else if (conn == CONN_WINDOW)
{
applyResourceDelta(energy, time, COST_MOVE_WINDOW_ENERGY, COST_MOVE_WINDOW_TIME);
currentRoom = targetRoom;
return true;
}
else if (conn == CONN_LOCKED_DOOR)
{
bool hasMasterKey = false;

for (int i = 0; i < inventoryCount; i++)
{
if (inventory[i] == ENT_MASTER_KEY)
{
hasMasterKey = true;
break;
}
}

if (!hasMasterKey)
{
cout << "Master Key required." << endl;
return false;
}

applyResourceDelta(energy, time, COST_MOVE_ORDINARY_ENERGY, COST_MOVE_ORDINARY_TIME);
currentRoom = targetRoom;
return true;
}
}

cout << "No passage." << endl;
return false;
}

int floorDiff = targetFloor - currentFloor;

if (currentRoom == 1 && targetRoom == 1 &&
(floorDiff == 1 || floorDiff == -1))
{
int smallerFloor = (targetFloor < currentFloor) ? targetFloor : currentFloor;

if (smallerFloor == 1 || smallerFloor == 2 || smallerFloor == 4)
{
applyResourceDelta(energy, time, COST_MOVE_ORDINARY_ENERGY, COST_MOVE_ORDINARY_TIME);
currentFloor = targetFloor;
currentRoom = targetRoom;
return true;
}
}

if ((currentFloor == 1 && targetFloor == 2) ||
(currentFloor == 2 && targetFloor == 1))
{
if ((currentRoom == 2 || currentRoom == 3) &&
(targetRoom == 2 || targetRoom == 3))
{
applyResourceDelta(energy, time, COST_MOVE_LIFT_ENERGY, COST_MOVE_LIFT_TIME);
currentFloor = targetFloor;
currentRoom = targetRoom;
return true;
}
}

bool lift2Floors =
(currentFloor == 2 || currentFloor == 4 || currentFloor == 5) &&
(targetFloor == 2 || targetFloor == 4 || targetFloor == 5) &&
(currentFloor != targetFloor);

if (lift2Floors && currentRoom == 4 && targetRoom == 4)
{
bool hasEmergencyCard = false;

for (int i = 0; i < inventoryCount; i++)
{
if (inventory[i] == ENT_EMERGENCY_CARD)
{
hasEmergencyCard = true;
break;
}
}

if (lift2Operational)
{
applyResourceDelta(energy, time, COST_MOVE_LIFT_ENERGY, COST_MOVE_LIFT_TIME);
currentFloor = targetFloor;
currentRoom = targetRoom;
return true;
}

if (hasEmergencyCard && emergencyTripsLeft > 0)
{
applyResourceDelta(energy, time, COST_MOVE_LIFT_ENERGY, COST_MOVE_LIFT_TIME);
emergencyTripsLeft--;
currentFloor = targetFloor;
currentRoom = targetRoom;
return true;
}

cout << "Lift 2 is not operational." << endl;
return false;
}

cout << "No passage." << endl;
return false;
}
bool readInt(int& value)
{
    cin >> value;

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Enter a number." << endl;
        return false;
    }

    return true;
}
void runSimulation(int& playerFloor, int& playerRoom,
int& energy, int& time, int& score,
char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
int startFloor = 0;
int startRoom = 0;
bool validStart = false;

cout << "Welcome to The Last Train!" << endl;

while (!validStart)
{
cout << "Enter starting floor (1-5): ";

if (!readInt(startFloor))
{
continue;
}

cout << "Enter starting room (1-4): ";

if (!readInt(startRoom))
{
continue;
}

if (validateStartingRoom(startFloor, startRoom, horizontalConn))
{
playerFloor = startFloor;
playerRoom = startRoom;
validStart = true;
}
else
{
cout << "Invalid starting room. Try again." << endl;
}
}

bool quitGame = false;

while (!checkEndConditions(energy, time, objectives) && !quitGame)
{
cout << endl;

renderAsciiBuilding(playerFloor, playerRoom);

renderDashboard(playerFloor, playerRoom, energy, time, score,
inventory, inventoryCount, emergencyTripsLeft);

renderRoomDetails(playerFloor, playerRoom, roomEntities,
entityCounts[playerFloor - 1][playerRoom - 1]);

renderObjectivesChecklist(objectives);

cout << endl;
cout << "Choose a command:" << endl;
cout << "1. Move" << endl;
cout << "2. Inspect" << endl;
cout << "3. Collect" << endl;
cout << "4. Use" << endl;
cout << "5. Unlock Cabinet" << endl;
cout << "6. Save Game" << endl;
cout << "7. Load Game" << endl;
cout << "8. Quit" << endl;

int choice = 0;

cout << "Enter choice: ";

if (!readInt(choice))
{
continue;
}

if (choice == 1)
{
int targetFloor = 0;
int targetRoom = 0;

cout << "Enter target floor: ";

if (!readInt(targetFloor))
{
continue;
}

cout << "Enter target room: ";

if (!readInt(targetRoom))
{
continue;
}

handleMoveCommand(targetFloor, targetRoom,
playerFloor, playerRoom,
energy, time,
horizontalConn,
inventory, inventoryCount,
emergencyTripsLeft,
objectives[OBJ_LIFT2_ACTIVE]);
}
else if (choice == 2)
{
handleInspectCommand(playerFloor, playerRoom,
energy, time,
roomEntities,
entityCounts[playerFloor - 1][playerRoom - 1],
objectives, score);
}
else if (choice == 3)
{
char itemSymbol;

cout << "Enter item symbol to collect: ";
cin >> itemSymbol;

handleCollectCommand(itemSymbol,
playerFloor, playerRoom,
energy, time, score,
roomEntities,
entityCounts[playerFloor - 1][playerRoom - 1],
inventory, inventoryCount,
objectives);
}
else if (choice == 4)
{
char itemSymbol;

cout << "Enter item symbol to use: ";
cin >> itemSymbol;

handleUseCommand(itemSymbol,
playerFloor, playerRoom,
energy, time, score,
inventory, inventoryCount,
objectives);
}
else if (choice == 5)
{
char code[MAX_LINE_LEN];

cout << "Enter cabinet code: ";
cin >> code;

bool unlocked = handleUnlockCabinetCommand(
code,
playerFloor,
playerRoom,
objectives,
score,
roomEntities,
entityCounts[playerFloor - 1][playerRoom - 1]);

if (unlocked)
{
applyResourceDelta(energy, time,
COST_ITEM_USE_ENERGY,
COST_ITEM_USE_TIME);
}
}
else if (choice == 6)
{
if (saveGameStateToFile("./out/savegame.txt",
playerFloor, playerRoom,
energy, time, score,
inventory, inventoryCount,
objectives, emergencyTripsLeft,
roomEntities, entityCounts))
{
cout << "Game saved successfully." << endl;
}
else
{
cout << "Unable to save game." << endl;
}
}
else if (choice == 7)
{
if (loadGameStateFromFile("./out/savegame.txt",
playerFloor, playerRoom,
energy, time, score,
inventory, inventoryCount,
objectives, emergencyTripsLeft,
roomEntities, entityCounts))
{
if (playerFloor < 1 || playerFloor > NUM_FLOORS ||
playerRoom < 1 || playerRoom > ROOMS_PER_FLOOR)
{
cout << "Save file has an invalid position." << endl;
return;
}

cout << "Game loaded successfully." << endl;
}
else
{
cout << "Unable to load game." << endl;
}
}
else if (choice == 8)
{
quitGame = true;
cout << "Leaving the game." << endl;
}
else
{
cout << "Invalid command." << endl;
}

if (objectives[OBJ_FUSE_INSTALLED] &&
objectives[OBJ_LIFT_PASS])
{
objectives[OBJ_LIFT2_ACTIVE] = true;
}
}

bool victory = objectives[OBJ_MISSION_WON];

if (!victory)
{
objectives[OBJ_MISSION_FAILED] = true;
}

if (victory)
{
cout << endl;
cout << "Congratulations! Mission completed!" << endl;
}
else
{
cout << endl;
cout << "Mission failed or game ended." << endl;
}

writeGameSummaryReport("./out/game_summary.txt",
score, energy, time,
objectives, victory);
}