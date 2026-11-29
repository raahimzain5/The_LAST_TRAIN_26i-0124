#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include <iostream>
using namespace std;
// Terminal UI and dashboard rendering using primitive parameters
void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score,
                     const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                     int emergencyTripsLeft) {
    cout << "Dashboard: " << endl;
    cout << "Current location: F" << playerFloor << " " << "R" << playerRoom << endl;
    cout << "Energy remaining: " << energy << "/" << MAX_ENERGY << endl;
    cout << "Time remaining: " << time << "/" << MAX_TIME << endl;
    cout << "Current score: " << score << "/" << "520" << endl;
    cout << "Emergency trips left for lift 2: " << emergencyTripsLeft << endl;
    cout << "Your current inventory: ";
    if (inventoryCount == 0)
        cout << "Empty" << endl;
    else {
        for (int i = 0; i < inventoryCount; i++) {
            cout << "[" << inventory[i] << "] " << getEntityName(inventory[i]);
            if (i < inventoryCount - 1) cout << ", ";
        }
        cout << endl;
    }
    clearScreen();
}

void renderRoomDetails(int floor, int room,
                       const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int entityCount) {
    int flooridx = floor - 1;
    int roomidx = room - 1;
    cout << "Room F" << floor << "-R" << room << " Contents---" << endl;
    if (entityCount <= 0) {
        cout << "Nothing in this room" << endl;
        return;
    }
    for (int i = 0; i < entityCount; i++) {
        char symbol = roomEntities[flooridx][roomidx][i];
        cout << "  (" << symbol << ") " << getEntityName(symbol) << endl;
    }
}


void renderAsciiBuilding(int playerFloor, int playerRoom) {
    cout << "          ---Building map---" << endl;
    cout << endl;
    for (int f = NUM_FLOORS; f >= 1; f--) {
        if (f == 4) 
            cout << "S3 | ";
        else if (f == 2) 
            cout << "S2 | ";
        else if (f == 1) 
            cout << "S1 | ";
        else 
            cout << "   | ";
        for (int r = 1; r <= ROOMS_PER_FLOOR; r++) {
            if (f == playerFloor && r == playerRoom) 
                cout << "[ *P* ]";
            else 
                cout << "[F" << f << "-R" << r << "]";
            if (r < ROOMS_PER_FLOOR) {
                if (f == 5 && (r == 1 || r == 2)) cout << " D ";
                else if (f == 5 && r == 3) cout << " W ";
                else if (f == 4 && r == 1) cout << " W ";
                else if (f == 4 && r == 2) cout << " # ";
                else if (f == 4 && r == 3) cout << " D ";
                else if (f == 3 && r == 1) cout << " L ";
                else if (f == 3 && r == 2) cout << " W ";
                else if (f == 3 && r == 3) cout << " D ";
                else if (f == 2 && (r == 1 || r == 3)) cout << " D ";
                else if (f == 2 && r == 2) cout << " L1";
                else if (f == 1 && r == 1) cout << " W ";
                else if (f == 1 && r == 2) cout << " L1";
                else if (f == 1 && r == 3) cout << " D ";
            }
        }
        if (f == 5 || f == 4 || f == 2) {
            cout << " | [L2]" << endl;
        } else {
            cout << " | " << endl;
        }
        cout << endl;
    }
    cout << endl;
    cout << "Legend: [*P*]=You, D=Door, W=Window, L=Locked, #=Wall, S1-S3=Stairs, L1/L2=Lifts" << endl;
    cout << endl;
}

void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]) {
    cout << "---Mission Objectives---" << endl;
    cout << (objectives[OBJ_MASTER_KEY] ? "[DONE] " : "[    ] ") << "Collect Master Key (<)" << endl;
    cout << (objectives[OBJ_CLUE_4] ? "[DONE] " : "[    ] ") << "Find Clue Digit 4 (F3-R2)" << endl;
    cout << (objectives[OBJ_CLUE_2] ? "[DONE] " : "[    ] ") << "Find Clue Digit 2 (F4-R3)" << endl;
    cout << (objectives[OBJ_CLUE_7] ? "[DONE] " : "[    ] ") << "Find Clue Digit 7 (F5-R1)" << endl;
    cout << (objectives[OBJ_CABINET_UNLOCKED] ? "[DONE] " : "[    ] ") << "Unlock Cabinet with Code 427" << endl;
    cout << (objectives[OBJ_TRAIN_KEY] ? "[DONE] " : "[    ] ") << "Acquire Train Key (^)" << endl;
    cout << (objectives[OBJ_FUSE_INSTALLED] ? "[DONE] " : "[    ] ") << "Install Fuse (*) at Control Panel (F3-R4)" << endl;
    cout << (objectives[OBJ_LIFT_PASS] ? "[DONE] " : "[    ] ") << "Acquire Lift Pass (" << endl;
    cout << (objectives[OBJ_PASSENGER_RESCUED] ? "[DONE] " : "[    ] ") << "Rescue Injured Passenger (F4-R1)" << endl;
    cout << (objectives[OBJ_CAT_SECURED] ? "[DONE] " : "[    ] ") << "Secure Stranded Cat (F3-R3)" << endl;
    cout << (objectives[OBJ_TRAIN_PREPARED] ? "[DONE] " : "[    ] ") << "Prepare & Board Train (F5-R2)" << endl;
}