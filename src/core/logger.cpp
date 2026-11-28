#include "logger.h"
#include "util.h"
#include <fstream>
#include <cstring>
#include <cstdlib>
#include<iostream>
using namespace std;
// File persistence for savegame.txt and game_summary.txt using primitive variables
bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    if (filename ==  nullptr)
        return false;
    ofstream file(filename);
    if (!file) return false;
    file << "Player floor= " << playerFloor << endl;
    file << "Player room= " << playerRoom << endl;
    file << "Energy= " << energy << endl;
    file << "Time= " << time << endl;
    file << "Score= " << score << endl;
    file << "Emergency trips= " << emergencyTripsLeft << endl;
    file << "Inventory= " << inventoryCount << endl;
    file << "Inventory items= " << endl;
    if (inventoryCount == 0)
        file << "None" << endl;
    else {
        for (int i = 0; i < inventoryCount; i++)
            file << inventory[i] << endl;
    }
    file << "Objectives= " << endl;
    for (int i = 0; i < NUM_OBJECTIVES; i++) {
        if (objectives[i])
            file << 1;
        else 
            file << 0;
        if (i < (NUM_OBJECTIVES - 1))
            file << " ";
    }
    file << endl;
    for (int i = 0; i < NUM_FLOORS; i++) {
        for (int j = 0; j < ROOMS_PER_FLOOR; j++) {
            int ecount = entityCounts[i][j];
            file << "Room: " << i + 1 << " Floor: " << j + 1 << "= " << ecount;
            for (int k = 0; k < MAX_ENTITIES_PER_ROOM; k++) 
                file << " " << roomEntities[i][j][k];
            file << endl;
        }
    }
    file.close();
    return true;
}

bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    if (filename == nullptr)
        return false;
    ifstream file(filename);
    if (!file) return false;
    inventoryCount = 0;
    for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++) 
        inventory[i] = ENT_NONE;
    for (int j = 0; j < NUM_FLOORS; j++) {
        for (int k = 0; k < ROOMS_PER_FLOOR; k++) {
            entityCounts[j][k] = 0;
            for (int l = 0; l < MAX_ENTITIES_PER_ROOM; l++) 
                roomEntities[j][k][l] = ENT_NONE;
        }
    }
    char line[MAX_LINE_LEN];
    while (file.getline(line, MAX_LINE_LEN)) {
        int colonpos = -1;
        for (int i = 0; line[i] != '\0'; i++) {
            if (line[i] == '=') {
                colonpos = i;
                break;
            }
        }
        if (colonpos == -1) 
            continue;
        line[colonpos] = '\0';
        char* key = line;
        char* val = &line[colonpos + 1];
        trimWhitespace(key);
        trimWhitespace(val);
        if (stringEquals(key, "Playerfloor")) 
            playerFloor = atoi(val);
        else if (stringEquals(key, "Playerroom")) 
            playerRoom = atoi(val);
        else if (stringEquals(key, "Energy")) 
            energy = atoi(val);
        else if (stringEquals(key, "Time")) 
            time = atoi(val);
        else if (stringEquals(key, "Score")) 
            score = atoi(val);
        else if (stringEquals(key, "Emergencytrips")) 
            emergencyTripsLeft = atoi(val);
        else if (stringEquals(key, "Inventory")) {
            inventoryCount = atoi(val);
            if (inventoryCount < 0) 
                inventoryCount = 0;
            if (inventoryCount > MAX_INVENTORY_CAPACITY)
                inventoryCount = MAX_INVENTORY_CAPACITY;
        } 
        else if (stringEquals(key, "Inventoryitems")) {
            if (!stringEquals(val, "None")) {
                int len = strlen(val);
                int limit = (len < inventoryCount) ? len : inventoryCount;
                for (int i = 0; i < limit; i++) 
                    inventory[i] = val[i];
            }
        } 
        else if (stringEquals(key, "Objectives")) {
            int objidx = 0;
            for (int i = 0; val[i] != '\0' && objidx < NUM_OBJECTIVES; i++) {
                if (val[i] == '1') {
                    objectives[objidx] = true;
                    objidx++;
                } 
                else if (val[i] == '0') {
                    objectives[objidx] = false;
                    objidx++;
                }
            }
        } 
        else if (strncmp(key, "Room:", 5) == 0 && strlen(key) >= 8) {
            int fidx = (key[5] - '1');
            int ridx = (key[7] - '1');
            if (fidx >= 0 && fidx < NUM_FLOORS && ridx >= 0 && ridx < ROOMS_PER_FLOOR) {
                int count = val[0] - '0';
                if (count < 0) 
                    count = 0;
                if (count > MAX_ENTITIES_PER_ROOM) 
                    count = MAX_ENTITIES_PER_ROOM;
                entityCounts[fidx][ridx] = count;
                int eidx = 0;
                for (int i = 1; val[i] != '\0' && eidx < count; i++) {
                    if (val[i] != ' ') {
                        roomEntities[fidx][ridx][eidx] = val[i];
                        eidx++;
                    }
                }
            }
        }
    }
    file.close();
    return true;
}


void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory) {
    if (filename == nullptr) {
        return;
    }
    ofstream file(filename);
    if (!file) {
        cout << "Error:could not write summary report to " << filename << endl;
        return;
    }
    file << "THE LAST TRAIN - GAME SUMMARY REPORT" << endl;
    clearScreen();
    file << "Result: " << (victory ? "Victory!!! :) (Train Departed Safely)" : "Defeat :( (Mission Incomplete)") << endl;
    file << "Final Score: " << score << "/520" << endl;
    file << "Remaining Energy : " << remainingEnergy << "/" << MAX_ENERGY << endl;
    file << "Remaining Time : " << remainingTime << "/" << MAX_TIME << endl;
    clearScreen();
    file << "Objectives checklist: " << endl;
    file << (objectives[OBJ_MASTER_KEY] ? "  [COMPLETED] " : "  [INCOMPLETE] ") << "Collect Master Key (<)" << endl;
    file << (objectives[OBJ_CLUE_4] ? "  [COMPLETED] " : "  [INCOMPLETE] ") << "Discover Clue Digit 4 (F3-R2)"<< endl;
    file << (objectives[OBJ_CLUE_2] ? "  [COMPLETED] " : "  [INCOMPLETE] ") << "Discover Clue Digit 2 (F4-R3)" << endl;
    file << (objectives[OBJ_CLUE_7] ? "  [COMPLETED] " : "  [INCOMPLETE] ") << "Discover Clue Digit 7 (F5-R1)" << endl;
    file << (objectives[OBJ_CABINET_UNLOCKED] ? "  [COMPLETED] " : "  [INCOMPLETE] ") << "Unlock Security Cabinet (Code 427)" << endl;
    file << (objectives[OBJ_TRAIN_KEY] ? "  [COMPLETED] " : "  [INCOMPLETE] ") << "Acquire Train Key (^)" << endl;
    file << (objectives[OBJ_FUSE_COLLECTED] ? "  [COMPLETED] " : "  [INCOMPLETE] ") << "Collect Fuse (*)" << endl;
    file << (objectives[OBJ_FUSE_INSTALLED] ? "  [COMPLETED] " : "  [INCOMPLETE] ") << "Install Fuse at Control Panel (F3-R4)" << endl;
    file << (objectives[OBJ_LIFT_PASS]? "  [COMPLETED] " : "  [INCOMPLETE] ") << "Acquire Lift Pass (()" << endl;
    file << (objectives[OBJ_LIFT2_ACTIVE] ? "  [COMPLETED] " : "  [INCOMPLETE] ") << "Restore Lift 2 Operational Status" << endl;
    file << (objectives[OBJ_PASSENGER_RESCUED] ? "  [COMPLETED] " : "  [INCOMPLETE] ") << "Rescue Injured Passenger (F4-R1)" << endl;
    file << (objectives[OBJ_CAT_CARRIER]? "  [COMPLETED] " : "  [INCOMPLETE] ") << "Collect Cat Carrier (@)" << endl;
    file << (objectives[OBJ_CAT_SECURED] ? "  [COMPLETED] " : "  [INCOMPLETE] ") << "Secure Stranded Cat (F3-R3)" << endl;
    file << (objectives[OBJ_TRAIN_PREPARED]? "  [COMPLETED] " : "  [INCOMPLETE] ") << "Prepare & Board Train (F5-R2)" << endl;
    clearScreen();
    file.close();
}
