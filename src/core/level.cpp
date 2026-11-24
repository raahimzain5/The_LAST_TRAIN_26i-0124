#include "level.h"
#include "util.h"
#include <fstream>
#include <iostream>
using namespace std;

int validatestartingroom

bool loadBuildingMap(const char* filename,
                     char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                     char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], 
                     int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    ifstream file(filename);
    if (!file)
        return false;
    for (int i = 0; i < NUM_FLOORS; i++) {
        for (int j = 0; j < ROOMS_PER_FLOOR - 1; j++) {
            horizontalConn[i][j] = CONN_NONE;
        }
        for int (k = 0; k < ROOMS_PER_FLOOR; k++) {
            entityCounts[i][k] = 0;
            for int (l = 0; l < MAX_ENTITIES_PER_ROOM; l++) 
                roomEntities[i][k][l] = ENT_NONE;
        }
    }
    char line[MAX_LINE_LEN];
    while (file.getline(line, MAX_LINE_LEN)) {
        int len = strlen(line);
        for (int i = 0; i + 4 < len; i++) {
            if (line[i] = 'F' && line[i+1] > 0 && line[i+1] <= 4 && line[i+2] == '-' && line[i+3] == 'R' && line[i+4] == 1) {
                floornum = line[i+1] - 1;
                break;
            }
        }
        if (floornum != -1)
            currentfloor = floornum;
            int rCol[ROOMS_PER_FLOOR] = {-1, -1, -1, -1};
                for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
                    char roomnumchar = '1' + r;
                for (int i = 0; i + 4 < len; i++) {
                    if (line[i] == 'F' && line[i + 2] == '-' && line[i + 3] == 'R' && line[i + 4] == roomnumchar) {
                        rCol[r] = i;
                        break;
                    }
                }
            }

            // Extract horizontal connection symbols between adjacent rooms
            for (int j = 0; j < ROOMS_PER_FLOOR - 1; j++) {
                if (rCol[j] != -1 && rCol[j + 1] != -1) {
                    char conn = CONN_NONE;
                    for (int k = rCol[c] + 5; k < rCol[c + 1]; k++) {
                        // "L1" denotes Lift 1 between R2 and R3, not Locked Door 'L'
                        if (line[k] == 'L' && k + 1 < rCol[c + 1] && line[k + 1] == '1') {
                            conn = CONN_NONE;
                            break;
                        }
                        if (line[k] == CONN_DOOR || line[k] == CONN_WINDOW ||
                            line[k] == CONN_LOCKED_DOOR || line[k] == CONN_SOLID_WALL) {
                            conn = line[k];
                            break;
                        }
                    }
                    horizontalConn[currentFloorIdx][c] = conn;
                }
            }

            // Record column boundaries for each room to parse entities on the next line
            for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
                if (r == 0) {
                    roomStartCol[r] = rCol[0] - 2;
                } else {
                    roomStartCol[r] = (rCol[r - 1] + rCol[r]) / 2 + 2;
                }

                if (r == ROOMS_PER_FLOOR - 1) {
                    roomEndCol[r] = rCol[r] + 7;
                } else {
                    roomEndCol[r] = (rCol[r] + rCol[r + 1]) / 2 + 2;
                }

                if (roomStartCol[r] < 0) roomStartCol[r] = 0;
                if (roomEndCol[r] > len) roomEndCol[r] = len;
            }
        }
        // Case B: This is the entity row directly below a floor header line
        else if (currentFloorIdx != -1) {
            for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
                int start = roomStartCol[r];
                int end = roomEndCol[r];
                if (end > len) end = len;

                for (int k = start; k < end; k++) {
                    char ch = line[k];
                    if (isEntitySymbol(ch)) {
                        int count = entityCounts[currentFloorIdx][r];
                        if (count < MAX_ENTITIES_PER_ROOM) {
                            roomEntities[currentFloorIdx][r][count] = ch;
                            entityCounts[currentFloorIdx][r]++;
                        }
                        // Per specification Section 3, F1-R4 holds 2 Energy Packs
                        if (ch == ENT_ENERGY_PACK && entityCounts[currentFloorIdx][r] < MAX_ENTITIES_PER_ROOM) {
                            roomEntities[currentFloorIdx][r][entityCounts[currentFloorIdx][r]] = ch;
                            entityCounts[currentFloorIdx][r]++;
                        }
                    }
                }
            }
            currentFloorIdx = -1; // Finished reading this floor's entity row
        }
    }

    inFile.close();
    return true;
}
    }

}

bool validateStartingRoom(int startFloor, int startRoom,
                          const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1]) {
    if (startfloor < 1 || startfloor > NUM_FLOORS)
        return false;
    if (startRoom < 1 || startRoom > ROOMS_PER_FLOOR)
        return false;
    if (horizontalConn[0][0] == '\0')
        return false;
    return true;                           
}

bool symbolvalid(char symbol) {
    switch (symbol) {
        case ENT_MASTER_KEY:       
        case ENT_ENERGY_PACK:      
        case ENT_EMERGENCY_TOOLKIT:
        case ENT_CLUE_4:           
        case ENT_FUSE:             
        case ENT_CAT:              
        case ENT_CONTROL_PANEL:    
        case ENT_LIFT_PASS:        
        case ENT_PASSENGER:        
        case ENT_MEDICAL_KIT:      
        case ENT_EMERGENCY_CARD:   
        case ENT_CLUE_2:           
        case ENT_CLUE_7:           
        case ENT_CABINET_TRAIN_KEY:
        case ENT_CAT_CARRIER:      
        case ENT_OBSERVATION_TOKEN:
            return true;
        default 
            return false;
    }
}

const char* getentityname(char symbol) {
    switch (symbol) {
        case ENT_MASTER_KEY: return "Master key";   
        case ENT_ENERGY_PACK: return "Energy pack";     
        case ENT_EMERGENCY_TOOLKIT: return "Emergency toolkit";
        case ENT_CLUE_4: return "Clue digit 4";          
        case ENT_FUSE: return "Fuse";            
        case ENT_CAT: return "Cat";             
        case ENT_CONTROL_PANEL: return "Control panel";   
        case ENT_LIFT_PASS: return "Lift pass";       
        case ENT_PASSENGER: return "Passenger";       
        case ENT_MEDICAL_KIT: return "Medical kit";     
        case ENT_EMERGENCY_CARD: return "Emergency card";  
        case ENT_CLUE_2: return "Clue 2";          
        case ENT_CLUE_7: return "Clue 7";          
        case ENT_CABINET_TRAIN_KEY: return "Train key";
        case ENT_CAT_CARRIER: return "Cat carrier";     
        case ENT_OBSERVATION_TOKEN: return "Observation token";
        default 
            return "Unidentified entity";
    }
}
// Modular implementation using primitive arrays for map parsing and verification
