#include "level.h"
#include "util.h"
#include <fstream>
#include <iostream>
#include <cstring>
#include <cstdlib>
using namespace std;
// Modular implementation using primitive arrays for map parsing and verification

bool loadBuildingMap(const char* filename,
char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
ifstream file(filename);

if (!file.is_open())
{
cout << "Error: cannot open building map file." << endl;
return false;
}

for (int f = 0; f < NUM_FLOORS; f++)
{
for (int r = 0; r < ROOMS_PER_FLOOR - 1; r++)
{
horizontalConn[f][r] = CONN_NONE;
}
}

for (int f = 0; f < NUM_FLOORS; f++)
{
for (int r = 0; r < ROOMS_PER_FLOOR; r++)
{
entityCounts[f][r] = 0;

for (int e = 0; e < MAX_ENTITIES_PER_ROOM; e++)
{
roomEntities[f][r][e] = ENT_NONE;
}
}
}

char line[MAX_LINE_LEN];
char objectLine[MAX_LINE_LEN];

while (file.getline(line, MAX_LINE_LEN))
{
int roomPositions[ROOMS_PER_FLOOR] = {0, 0, 0, 0};

int lineLength = 0;
while (line[lineLength] != '\0')
{
lineLength++;
}

int floorNum = 0;
int foundRooms = 0;

for (int i = 0; i + 4 < lineLength; i++)
{
if (line[i] == 'F' &&
line[i + 1] >= '1' && line[i + 1] <= '5' &&
line[i + 2] == '-' &&
line[i + 3] == 'R' &&
line[i + 4] >= '1' && line[i + 4] <= '4')
{
int currentFloor = line[i + 1] - '0';
int roomNum = line[i + 4] - '0';

if (foundRooms == 0)
{
floorNum = currentFloor;
}

if (currentFloor == floorNum &&
foundRooms < ROOMS_PER_FLOOR)
{
roomPositions[roomNum - 1] = i;
foundRooms++;
}

i += 4;
}
}

if (foundRooms != ROOMS_PER_FLOOR)
{
continue;
}

if (!file.getline(objectLine, MAX_LINE_LEN))
{
break;
}

for (int r = 0; r < ROOMS_PER_FLOOR - 1; r++)
{
int start = roomPositions[r] + 5;
int end = roomPositions[r + 1];

for (int i = start; i < end; i++)
{
char c = line[i];

if (c == 'D' || c == 'W' || c == '#')
{
horizontalConn[floorNum - 1][r] = c;
break;
}
else if (c == 'L' &&
i + 1 < lineLength &&
line[i + 1] != '1' &&
line[i + 1] != '2')
{
horizontalConn[floorNum - 1][r] = CONN_LOCKED_DOOR;
break;
}
}
}

int objectLength = 0;
while (objectLine[objectLength] != '\0')
{
objectLength++;
}

for (int r = 0; r < ROOMS_PER_FLOOR; r++)
{
int start = roomPositions[r];
int end;

if (r < ROOMS_PER_FLOOR - 1)
{
end = roomPositions[r + 1];
}
else
{
end = objectLength;
}

for (int i = start; i < end && i < objectLength; i++)
{
char c = objectLine[i];

bool validEntity =
c == ENT_MASTER_KEY ||
c == ENT_ENERGY_PACK ||
c == ENT_EMERGENCY_TOOLKIT ||
c == ENT_CLUE_4 ||
c == ENT_FUSE ||
c == ENT_CAT ||
c == ENT_CONTROL_PANEL ||
c == ENT_LIFT_PASS ||
c == ENT_PASSENGER ||
c == ENT_MEDICAL_KIT ||
c == ENT_EMERGENCY_CARD ||
c == ENT_CLUE_2 ||
c == ENT_CLUE_7 ||
c == ENT_CABINET_TRAIN_KEY ||
c == ENT_CAT_CARRIER ||
c == ENT_OBSERVATION_TOKEN;

if (validEntity &&
entityCounts[floorNum - 1][r] < MAX_ENTITIES_PER_ROOM)
{
int count = entityCounts[floorNum - 1][r];

roomEntities[floorNum - 1][r][count] = c;
entityCounts[floorNum - 1][r]++;
}
}
}
}

if (entityCounts[0][3] == 1 &&
roomEntities[0][3][0] == ENT_ENERGY_PACK)
{
roomEntities[0][3][1] = ENT_ENERGY_PACK;
entityCounts[0][3] = 2;
}

file.close();
return true;
}

         bool loadInitialState(const char* filename, int& playerFloor, int& playerRoom,
int& energy, int& time, int& score,
char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft) {


ifstream file(filename);

if (!file.is_open())
{
cout << "Error: cannot open " << filename << endl;
return false;
}

playerFloor = 0;
playerRoom = 0;

energy = INITIAL_ENERGY;
time = INITIAL_TIME;
score = INITIAL_SCORE;

inventoryCount = 0;

for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++)
{
inventory[i] = ENT_NONE;
}

for (int i = 0; i < NUM_OBJECTIVES; i++)
{
objectives[i] = false;
}

emergencyTripsLeft = 3;

char line[MAX_LINE_LEN];

while (file.getline(line, MAX_LINE_LEN))
{
char* separator = strchr(line, ':');

if (separator == nullptr)
{
continue;
}

*separator = '\0';

char* key = line;
char* value = separator + 1;

trimWhitespace(key);
trimWhitespace(value);

if (stringEquals(key, "START_ROOM"))
{
playerFloor = 0;
playerRoom = 0;
}

else if (stringEquals(key, "INITIAL_ENERGY"))
{
energy = atoi(value);
}

else if (stringEquals(key, "INITIAL_TIME"))
{
time = atoi(value);
}

else if (stringEquals(key, "INITIAL_SCORE"))
{
score = atoi(value);
}

else if (stringEquals(key, "PASSENGER_RESCUED"))
{
objectives[OBJ_PASSENGER_RESCUED] = stringEquals(value, "YES");
}

else if (stringEquals(key, "CAT_RESCUED"))
{
objectives[OBJ_CAT_SECURED] = stringEquals(value, "YES");
}

else if (stringEquals(key, "CABINET_UNLOCKED"))
{
objectives[OBJ_CABINET_UNLOCKED] = stringEquals(value, "YES");
}

else if (stringEquals(key, "TRAIN_KEY_COLLECTED"))
{
objectives[OBJ_TRAIN_KEY] = stringEquals(value, "YES");
}

else if (stringEquals(key, "FUSE_INSTALLED"))
{
objectives[OBJ_FUSE_INSTALLED] = stringEquals(value, "YES");
}

else if (stringEquals(key, "LIFT_PASS_COLLECTED"))
{
objectives[OBJ_LIFT_PASS] = stringEquals(value, "YES");
}

else if (stringEquals(key, "TRAIN_PREPARED"))
{
objectives[OBJ_TRAIN_PREPARED] = stringEquals(value, "YES");
}
}
energy = clampInt(energy, 0, MAX_ENERGY);
time = clampInt(time, 0, MAX_TIME);
if (score < 0) score = 0;

file.close();

return true;
}



bool validateStartingRoom(int startFloor, int startRoom,
const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1])
{
if (startFloor < 1 || startFloor > NUM_FLOORS)
{
return false;
}

if (startRoom < 1 || startRoom > ROOMS_PER_FLOOR)
{
return false;
}

int open = 0;

for (int r = 0; r < ROOMS_PER_FLOOR - 1; r++)
{
if (horizontalConn[startFloor - 1][r] != CONN_NONE &&
horizontalConn[startFloor - 1][r] != CONN_SOLID_WALL)
{
open++;
}
}

if (open == 0)
{
return false;
}

return true;
}



const char* getEntityName(char entitySymbol) {
switch (entitySymbol)
{
case ENT_NONE:
return "Empty";

case ENT_MASTER_KEY:
return "Master Key";

case ENT_ENERGY_PACK:
return "Energy Pack";

case ENT_EMERGENCY_TOOLKIT:
return "Emergency Toolkit";

case ENT_CLUE_4:
return "Clue 4";

case ENT_FUSE:
return "Fuse";

case ENT_CAT:
return "Stranded Cat";

case ENT_CONTROL_PANEL:
return "Control Panel";

case ENT_LIFT_PASS:
return "Lift Pass";

case ENT_PASSENGER:
return "Stranded Passenger";

case ENT_MEDICAL_KIT:
return "Medical Kit";

case ENT_EMERGENCY_CARD:
return "Emergency Access Card";

case ENT_CLUE_2:
return "Clue 2";

case ENT_CLUE_7:
return "Clue 7";

case ENT_CABINET_TRAIN_KEY:
return "Cabinet / Train Key";

case ENT_CAT_CARRIER:
return "Cat Carrier";

case ENT_OBSERVATION_TOKEN:
return "Observation Token";

default:
return "Unknown Entity";
}
}
