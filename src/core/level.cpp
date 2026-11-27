#include "level.h"
#include "util.h"
#include <fstream>
#include <iostream>
#include <cstdlib>
using namespace std;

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
    int currentflooridx = -1;
    int roomstartcol[ROOMS_PER_FLOOR] = {0};
    int roomendcol[ROOMS_PER_FLOOR] = {0};
    while (file.getline(line, MAX_LINE_LEN)) {
        int len = strlen(line);
        int floornum = -1;
        for (int i = 0; i + 4 < len; i++) {
            if (line[i] == 'F' && line[i+1] > 0 && line[i+1] <= 4 && line[i+2] == '-' && line[i+3] == 'R' && line[i+4] == 1) {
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
            for (int j = 0; j < ROOMS_PER_FLOOR - 1; j++) {
                if (rCol[j] != -1 && rCol[j + 1] != -1) {
                    char conn = CONN_NONE;
                    for (int k = rCol[j] + 5; k < rCol[j + 1]; k++) {
                        if (line[k] == 'L' && k + 1 < rCol[j + 1] && line[k + 1] == '1') {
                            conn = CONN_NONE;
                            break;
                        }
                        if (line[k] == CONN_DOOR || line[k] == CONN_WINDOW || line[k] == CONN_LOCKED_DOOR || line[k] == CONN_SOLID_WALL) {
                            conn = line[k];
                            break;
                        }
                    }
                    horizontalConn[currentflooridx][c] = conn;
                }
            }
            for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
                if (r == 0) 
                    roomstartcol[r] = rCol[0] - 2;
                else 
                    roomstartcol[r] = (rCol[r - 1] + rCol[r]) / 2 + 2;
                if (r == ROOMS_PER_FLOOR - 1) 
                    roomendcol[r] = rCol[r] + 7; 
                else 
                    roomendcol[r] = (rCol[r] + rCol[r + 1]) / 2 + 2;
                if (roomstartcol[r] < 0) roomstartcol[r] = 0;
                if (roomendcol[r] > len) roomendcol[r] = len;
            }
        }
        else if (currentflooridx != -1) {
            for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
                int start = roomstartcol[r];
                int end = roomendcol[r];
                if (end > len) end = len;
                for (int k = start; k < end; k++) {
                    char ch = line[k];
                    if (symbolvalid(ch)) {
                        int count = entityCounts[currentFloorIdx][r];
                        if (count < MAX_ENTITIES_PER_ROOM) {
                            roomEntities[currentflooridx][r][count] = ch;
                            entityCounts[currentflooridx][r]++;
                        }
                        if (ch == ENT_ENERGY_PACK && entityCounts[currentflooridx][r] < MAX_ENTITIES_PER_ROOM) {
                            roomEntities[currentflooridx][r][entityCounts[currentflooridx][r]] = ch;
                            entityCounts[currentflooridx][r]++;
                        }
                    }
                }
            }
            currentflooridx = -1;
        }
    file.close();
    return true;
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


const char* getEntityName(char symbol) {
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

bool loadInitialState(const char* filename,
                      int& playerFloor, int& playerRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft) {
    ifstream file(filename);
    if (!file) 
        return false;
    energy = INITIAL_ENERGY;
    time = INITIAL_TIME;
    score = INITIAL_SCORE;
    inventoryCount = 0;
    emergencyTripsLeft = 0;
    for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++) 
        inventory[i] = ENT_NONE;
    for (int i = 0; i < NUM_OBJECTIVES; i++) 
        objectives[i] = false;
    bool playerselects = true;
    char line[MAX_LINE_LEN];
    while (file.getline(line, MAX_LINE_LEN)) {
        int colonpos = -1;
        for (int i = 0; line[i] != '\0'; i++) {
            if (line[i] == ':') {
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
        if (stringEquals(key, "INITIAL_ENERGY")) 
            energy = atoi(val);
        else if (stringEquals(key, "INITIAL_TIME")) 
            time = atoi(val);
        else if (stringEquals(key, "INITIAL_SCORE")) 
            score = atoi(val);
        else if (stringEquals(key, "START_ROOM")) {
            if (stringEquals(val, "PLAYER_SELECTS")) 
                playerselects = true;
            else if (strlen(val) >= 5 && val[0] == 'F' && val[3] == 'R') {
                playerFloor = val[1] - '0';
                playerRoom = val[4] - '0';
                playerselects = false;
            }
        } 
        else if (stringEquals(key, "PASSENGER_RESCUED") && stringEquals(val, "YES")) 
            objectives[OBJ_PASSENGER_RESCUED] = true;
        else if (stringEquals(key, "CAT_RESCUED") && stringEquals(val, "YES")) 
            objectives[OBJ_CAT_SECURED] = true;
        else if (stringEquals(key, "CABINET_UNLOCKED") && stringEquals(val, "YES")) 
            objectives[OBJ_CABINET_UNLOCKED] = true;
        else if (stringEquals(key, "TRAIN_KEY_COLLECTED") && stringEquals(val, "YES")) 
            objectives[OBJ_TRAIN_KEY] = true;
        else if (stringEquals(key, "FUSE_INSTALLED") && stringEquals(val, "YES"))  {
            objectives[OBJ_FUSE_INSTALLED] = true;
            objectives[OBJ_LIFT2_ACTIVE] = true;
        } 
        else if (stringEquals(key, "LIFT_PASS_COLLECTED") && stringEquals(val, "YES")) 
            objectives[OBJ_LIFT_PASS] = true;
        else if (stringEquals(key, "TRAIN_PREPARED") && stringEquals(val, "YES")) 
            objectives[OBJ_TRAIN_PREPARED] = true;
    file.close();
    if (playerselects) {
        char validConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1];
        validConn[0][0] = CONN_WINDOW;
        while (true) {
            cout << "Select starting Floor (1-" << NUM_FLOORS << "): ";
            if (!(cin >> playerFloor)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input. Please enter a number" << endl;
                continue;
            }
            cout << "Select starting Room (1-" << ROOMS_PER_FLOOR << "): ";
            if (!(cin >> playerRoom)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input. Please enter a number" << endl;
                continue;
            }
            if (validateStartingRoom(playerFloor, playerRoom, validConn)) 
                break;
            cout << "Invalid room! Floor must be 1-5 and Room must be 1-4" << endl;
        }
    }
    return true;
}#include <fstream>
#include <iostream>
#include <cstring>
#include <cctype>

bool loadBuildingMap(const char* filename,
                     char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                     char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                     int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]);

bool loadInitialState(const char* filename,
                      int& playerFloor, int& playerRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft);

bool validateStartingRoom(int startFloor, int startRoom,
                          const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1]);

const char* getEntityName(char entitySymbol);
// Modular implementation using primitive arrays for map parsing and verification

const char* getEntityName(char entitySymbol)
{
    switch (entitySymbol)
    {
        case ENT_MASTER_KEY:        return "Master Key";
        case ENT_ENERGY_PACK:       return "Energy Pack";
        case ENT_EMERGENCY_TOOLKIT: return "Emergency Toolkit";
        case ENT_CLUE_4:            return "Clue 4";
        case ENT_FUSE:              return "Fuse";
        case ENT_CAT:               return "Cat";
        case ENT_CONTROL_PANEL:     return "Control Panel";
        case ENT_LIFT_PASS:         return "Lift Pass";
        case ENT_PASSENGER:         return "Passenger";
        case ENT_MEDICAL_KIT:       return "Medical Kit";
        case ENT_EMERGENCY_CARD:    return "Emergency Access Card";
        case ENT_CLUE_2:            return "Clue 2";
        case ENT_CLUE_7:            return "Clue 7";
        case ENT_CABINET_TRAIN_KEY: return "Cabinet / Train Key";
        case ENT_CAT_CARRIER:      return "Cat Carrier";
        case ENT_OBSERVATION_TOKEN: return "Observation Token";
        default:                    return "Unknown";
    }
}

