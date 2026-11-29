#include "logger.h"
#include "util.h"

// File persistence for savegame.txt and game_summary.txt using primitive variables
#include <iostream>
#include <fstream>

using namespace std;
//  IN FUNCTION 1 SAVE GAME STATE TO FILE
// is mein poori game ki current situation save h rhi hy

bool saveGameStateToFile(
    const char* filename,
    int playerFloor, int playerRoom,
    int energy, int time, int score,
    const char inventory[MAX_INVENTORY_CAPACITY],
    int inventoryCount,
    const bool objectives[NUM_OBJECTIVES],
    int emergencyTripsLeft,
    const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]
) {

    // Open file for writing (ofstream sy u can write into the file)
    ofstream file(filename);

    // Check if file opened successfully (agr open ni hui to return false)
    if (!file.is_open()) {
        return false;
    }

    // player ki sari current info save h rhi hy
    file << playerFloor << endl;
    file << playerRoom << endl;
    file << energy << endl;
    file << time << endl;
    file << score << endl;
    file << inventoryCount << endl;

    // inventory items ya characters ko int mein save kr rhy hein
    for (int i = 0; i < inventoryCount; i++) {
        file << static_cast<int>(inventory[i]) << endl;
    }
    // Saving objective completion status
    for (int i = 0; i < NUM_OBJECTIVES; i++) {
        file << objectives[i] << endl;
    }
    file << emergencyTripsLeft << endl;

    // Saving entities present in each room
    for (int floor = 0; floor < NUM_FLOORS; floor++) {

        for (int room = 0; room < ROOMS_PER_FLOOR; room++) {

            // Save number of entities in this room(hr floor pr kitny floors hein)
            file << entityCounts[floor][room] << endl;

            // Save each entity
            for (int i = 0; i < entityCounts[floor][room]; i++) {

                file << static_cast<int>(
                    roomEntities[floor][room][i]
                ) << endl;

            }
        }
    }

    // Close the file
    file.close();

    return true;
}
//in FUNCTION 2 LOAD GAME STATE FROM FILE

bool loadGameStateFromFile(
    const char* filename,
    int& playerFloor, int& playerRoom,
    int& energy, int& time, int& score,
    char inventory[MAX_INVENTORY_CAPACITY],
    int& inventoryCount,
    bool objectives[NUM_OBJECTIVES],
    int& emergencyTripsLeft,
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]
) {

    // Open file for reading(ifstream sy read kr skty hein file)
    ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    // Load player information(agr yay sari info nai hy to return false krna hy)
    if (!(file >> playerFloor
              >> playerRoom
              >> energy
              >> time
              >> score
              >> inventoryCount)) {
        return false;
    }

    // Check inventory size(size validation h rhi)
    if (inventoryCount < 0 ||
        inventoryCount > MAX_INVENTORY_CAPACITY) {
        return false;
    }

    // Loading inventory items
    for (int i = 0; i < inventoryCount; i++) {

        int item;

        if (!(file >> item)) {
            return false;
        }

        inventory[i] = static_cast<char>(item);
    }

    // Load objective completion status(hr cheez ko load krny k sath validation h rhi h)
    for (int i = 0; i < NUM_OBJECTIVES; i++) {

        int completed;

        if (!(file >> completed)) {
            return false;
        }

        objectives[i] = (completed != 0);
    }

    // Load emergency trips
    if (!(file >> emergencyTripsLeft)) {
        return false;
    }

    // Load entities in each room
    for (int floor = 0; floor < NUM_FLOORS; floor++) {

        for (int room = 0; room < ROOMS_PER_FLOOR; room++) {

           
            if (!(file >> entityCounts[floor][room])) {
                return false;
            }

            // Check entity count
            if (entityCounts[floor][room] < 0 ||
                entityCounts[floor][room] > MAX_ENTITIES_PER_ROOM) {
                return false;
            }

            // Load individual entities(alag alag entities )
            for (int i = 0; i < entityCounts[floor][room]; i++) {

                int entity;

                if (!(file >> entity)) {
                    return false;
                }

                roomEntities[floor][room][i] =
                    static_cast<char>(entity);
            }
        }
    }

    // Close the file
    file.close();

    return true;
}
//in FUNCTION 3: WRITing GAME SUMMARY REPORT

void writeGameSummaryReport(
    const char* filename,
    int score,
    int remainingEnergy,
    int remainingTime,
    const bool objectives[NUM_OBJECTIVES],
    bool victory
) {

    ofstream file(filename);

    // Checking
    if (!file.is_open()) {
        cerr << "Error: Could not create game summary file.\n";
        return;
    }

    file << "====================================\n";
    file << "       THE LAST TRAIN SUMMARY       \n";
    file << "====================================\n\n";

    file << "Final Score: " << score << endl;

    file << "Remaining Energy: "
         << remainingEnergy << endl;

    file << "Remaining Time: "
         << remainingTime << endl;

    // jeet gya ya haar gya
    file << "\nMission Status: ";

    if (victory) {
        file << "VICTORY\n";
    }
    else {
        file << "DEFEAT\n";
    }

    //objective checklist
    file << "\nOBJECTIVE CHECKLIST\n";
    file << "------------------------------------\n";

    for (int i = 0; i < NUM_OBJECTIVES; i++) {

        file << "Objective " << i + 1 << ": ";

        if (objectives[i]) {
            file << "COMPLETED";
        }
        else {
            file << "NOT COMPLETED";
        }

        file << endl;
    }

    file << "------------------------------------\n";

    // Close the file
    file.close();
}
