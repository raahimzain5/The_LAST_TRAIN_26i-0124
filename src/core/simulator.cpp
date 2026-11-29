#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"

// Modular simulation loop using primitive variables
#include "level.h"

#include <iostream>
using namespace std;


bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY],
                       int inventoryCount,
                       int& emergencyTripsLeft,
                       bool lift2Operational)
{
    if (targetFloor < 1 || targetFloor > NUM_FLOORS ||
        targetRoom < 1 || targetRoom > ROOMS_PER_FLOOR)
    {
        cout << "Invalid destination!" << endl;
        return false;
    }

    if (currentFloor == targetFloor && currentRoom == targetRoom)
    {
        cout << "You are already in this room!" << endl;
        return false;
    }

    char connType = CONN_NONE;
    bool connected = false;
    bool emergencyJourney = false;

    if (currentFloor == targetFloor)
    {
        connected = isDirectlyConnected(
            currentFloor, currentRoom,
            targetFloor, targetRoom,
            horizontalConn, connType
        );
    }
    else
    {
        if ((currentFloor == 1 && currentRoom == 1 &&
             targetFloor == 2 && targetRoom == 1) ||
            (currentFloor == 2 && currentRoom == 1 &&
             targetFloor == 1 && targetRoom == 1) ||
            (currentFloor == 2 && currentRoom == 1 &&
             targetFloor == 3 && targetRoom == 1) ||
            (currentFloor == 3 && currentRoom == 1 &&
             targetFloor == 2 && targetRoom == 1) ||
            (currentFloor == 4 && currentRoom == 1 &&
             targetFloor == 5 && targetRoom == 1) ||
            (currentFloor == 5 && currentRoom == 1 &&
             targetFloor == 4 && targetRoom == 1))
        {
            connType = 'S';
            connected = true;
        }
        else if (canUseLift1(currentFloor, targetFloor) &&
                 (currentRoom == 2 || currentRoom == 3) &&
                 (currentRoom == 2 || currentRoom == 3))
        {
            connType = '1';
            connected = true;
        }
        else if (currentRoom == 4 && targetRoom == 4 &&
                 ((currentFloor == 2 || currentFloor == 4 ||
                   currentFloor == 5) &&
                  (targetFloor == 2 || targetFloor == 4 ||
                   targetFloor == 5)) &&
                 currentFloor != targetFloor)
        {
            if (canUseLift2(currentFloor, targetFloor,
                            lift2Operational, emergencyTripsLeft))
            {
                connType = '2';
                connected = true;

                if (!lift2Operational)
                {
                    emergencyJourney = true;
                }
            }
        }
    }

    if (!connected)
    {
        cout << "No direct connection to this room!" << endl;
        return false;
    }

    if (connType == CONN_LOCKED_DOOR && !unlockFloor3Door(inventory, inventoryCount))
    {
        cout << "The Floor 3 door is locked! You need the Master Key (<)." << endl;
        return false;
    }

    if (!canTraverse(targetFloor, targetRoom, connType,
                     inventory, inventoryCount,
                     emergencyTripsLeft, lift2Operational))
    {
        cout << "You cannot use this connection!" << endl;
        return false;
    }

    int energyCost = 0;
    int timeCost = 0;

    if (connType == CONN_WINDOW)
    {
        energyCost = -COST_MOVE_WINDOW_ENERGY;
        timeCost = -COST_MOVE_WINDOW_TIME;
    }
    else if (connType == '1' || connType == '2')
    {
        energyCost = -COST_MOVE_LIFT_ENERGY;
        timeCost = -COST_MOVE_LIFT_TIME;
    }
    else
    {
        energyCost = -COST_MOVE_ORDINARY_ENERGY;
        timeCost = -COST_MOVE_ORDINARY_TIME;
    }

    if (energy < energyCost || time < timeCost)
    {
        cout << "Insufficient Energy or Time!" << endl;
        return false;
    }

    applyResourceDelta(
        energy, time,
        -energyCost, -timeCost
    );

    if (emergencyJourney)
    {
        emergencyTripsLeft--;
    }

    currentFloor = targetFloor;
    currentRoom = targetRoom;

    cout << "Movement successful!" << endl;
    cout << "Current location: F" << currentFloor
         << "-R" << currentRoom << endl;

    return true;
}


bool handleInspectCommand(
    int currentFloor, int currentRoom,
    int& energy, int& time,
    const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int entityCount,
    bool objectives[NUM_OBJECTIVES],
    int& score)
{
    (void)objectives;
    (void)score;

    if (currentFloor < 1 || currentFloor > NUM_FLOORS ||
        currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR)
    {
        cout << "Invalid current location!" << endl;
        return false;
    }

    if (energy < -COST_INSPECT_ENERGY ||
        time < -COST_INSPECT_TIME)
    {
        cout << "Insufficient Energy or Time!" << endl;
        return false;
    }

    applyResourceDelta(
        energy, time,
        COST_INSPECT_ENERGY,
        COST_INSPECT_TIME
    );

    cout << "\n========== ROOM INSPECTION ==========\n";
    cout << "Floor: " << currentFloor << endl;
    cout << "Room: " << currentRoom << endl;

    if (entityCount <= 0)
    {
        cout << "No objects found in this room." << endl;
    }
    else
    {
        cout << "Objects found:" << endl;

        for (int i = 0; i < entityCount; i++)
        {
            char symbol = roomEntities[currentFloor - 1]
                                        [currentRoom - 1][i];

            cout << i + 1 << ". "
                 << getEntityName(symbol)
                 << " [" << symbol << "]" << endl;
        }
    }

    cout << "=====================================\n";

    return true;
}


bool handleCollectCommand(
    char itemSymbol,
    int currentFloor, int currentRoom,
    int& energy, int& time, int& score,
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int& entityCount,
    char inventory[MAX_INVENTORY_CAPACITY],
    int& inventoryCount,
    bool objectives[NUM_OBJECTIVES], int &emergencyTripsLeft)
{
    if (currentFloor < 1 || currentFloor > NUM_FLOORS ||
        currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR)
    {
        cout << "Invalid current location!" << endl;
        return false;
    }

    if (energy < -COST_ITEM_PICKUP_ENERGY ||
        time < -COST_ITEM_PICKUP_TIME)
    {
        cout << "Insufficient Energy or Time!" << endl;
        return false;
    }

    int itemIndex = -1;

    for (int i = 0; i < entityCount; i++)
    {
        if (roomEntities[currentFloor - 1]
                        [currentRoom - 1][i] == itemSymbol)
        {
            itemIndex = i;
            break;
        }
    }

    if (itemIndex == -1)
    {
        cout << "Item not found in this room!" << endl;
        return false;
    }

    if (itemSymbol == ENT_CONTROL_PANEL)
    {
        cout << "The Control Panel cannot be collected." << endl;
        return false;
    }

    if (itemSymbol == ENT_CAT)
    {
        if (!objectives[OBJ_CAT_CARRIER] ||
            !hasItem(inventory, inventoryCount, ENT_CAT_CARRIER))
        {
            cout << "You need the Cat Carrier to rescue the cat!" << endl;
            return false;
        }

        applyResourceDelta(
            energy, time,
            COST_ITEM_PICKUP_ENERGY,
            COST_ITEM_PICKUP_TIME
        );

        objectives[OBJ_CAT_SECURED] = true;

        removeItem(inventory, inventoryCount, ENT_CAT_CARRIER);

        for (int i = itemIndex; i < entityCount - 1; i++)
        {
            roomEntities[currentFloor - 1]
                        [currentRoom - 1][i] =
            roomEntities[currentFloor - 1]
                        [currentRoom - 1][i + 1];
        }

        entityCount--;

        roomEntities[currentFloor - 1]
                    [currentRoom - 1][entityCount] = ENT_NONE;

        applyScoreDelta(score, SCORE_SECURE_CAT);

        cout << "Cat rescued successfully!" << endl;
        return true;
    }

    if (itemSymbol == ENT_PASSENGER)
    {
        applyResourceDelta(
            energy, time,
            COST_ITEM_PICKUP_ENERGY,
            COST_ITEM_PICKUP_TIME
        );

        objectives[OBJ_PASSENGER_RESCUED] = true;

        for (int i = itemIndex; i < entityCount - 1; i++)
        {
            roomEntities[currentFloor - 1]
                        [currentRoom - 1][i] =
            roomEntities[currentFloor - 1]
                        [currentRoom - 1][i + 1];
        }

        entityCount--;

        roomEntities[currentFloor - 1]
                    [currentRoom - 1][entityCount] = ENT_NONE;

        applyScoreDelta(score, SCORE_RESCUE_PASSENGER);

        cout << "Passenger rescued successfully!" << endl;
        return true;
    }

    if (inventoryCount >= MAX_INVENTORY_CAPACITY)
    {
        cout << "Inventory is full!" << endl;
        return false;
    }

    if (!addItem(inventory, inventoryCount, itemSymbol))
    {
        cout << "Unable to collect item!" << endl;
        return false;
    }

    for (int i = itemIndex; i < entityCount - 1; i++)
    {
        roomEntities[currentFloor - 1]
                    [currentRoom - 1][i] =
        roomEntities[currentFloor - 1]
                    [currentRoom - 1][i + 1];
    }

    entityCount--;

    roomEntities[currentFloor - 1]
                [currentRoom - 1][entityCount] = ENT_NONE;

    applyResourceDelta(
        energy, time,
        COST_ITEM_PICKUP_ENERGY,
        COST_ITEM_PICKUP_TIME
    );

    cout << "Collected: " << getEntityName(itemSymbol) << endl;

    switch (itemSymbol)
    {
        case ENT_MASTER_KEY:
            objectives[OBJ_MASTER_KEY] = true;
            applyScoreDelta(score, SCORE_KEY_COLLECT);
            break;

        case ENT_CLUE_4:
            objectives[OBJ_CLUE_4] = true;
            applyScoreDelta(score, SCORE_CLUE_FOUND);
            break;

        case ENT_CLUE_2:
            objectives[OBJ_CLUE_2] = true;
            applyScoreDelta(score, SCORE_CLUE_FOUND);
            break;

        case ENT_CLUE_7:
            objectives[OBJ_CLUE_7] = true;
            applyScoreDelta(score, SCORE_CLUE_FOUND);
            break;

        case ENT_FUSE:
            objectives[OBJ_FUSE_COLLECTED] = true;
            break;

        case ENT_EMERGENCY_CARD:
            emergencyTripsLeft = 3;
            break;
        
        case ENT_LIFT_PASS:
            objectives[OBJ_LIFT_PASS] = true;
            applyScoreDelta(score, SCORE_LIFT_PASS);

            if (objectives[OBJ_FUSE_INSTALLED])
            {
                objectives[OBJ_LIFT2_ACTIVE] = true;
            }
            break;

        case ENT_CAT_CARRIER:
            objectives[OBJ_CAT_CARRIER] = true;
            break;

        case ENT_CABINET_TRAIN_KEY:
            objectives[OBJ_TRAIN_KEY] = true;
            applyScoreDelta(score, SCORE_TRAIN_KEY);
            break;

        default:
            break;
    }

    return true;
}


bool handleUseCommand(
    char itemSymbol,
    int currentFloor, int currentRoom,
    int& energy, int& time, int& score,
    char inventory[MAX_INVENTORY_CAPACITY],
    int& inventoryCount,
    bool objectives[NUM_OBJECTIVES])
{
    if (!hasItem(inventory, inventoryCount, itemSymbol))
    {
        cout << "You do not have this item!" << endl;
        return false;
    }

    if (itemSymbol == ENT_FUSE)
    {
        if (currentFloor != 3 || currentRoom != 4)
        {
            cout << "You must be at the Control Panel!" << endl;
            return false;
        }

        if (objectives[OBJ_FUSE_INSTALLED])
        {
            cout << "Fuse is already installed!" << endl;
            return false;
        }

        if (energy < -COST_ITEM_USE_ENERGY ||
            time < -COST_ITEM_USE_TIME)
        {
            cout << "Insufficient Energy or Time!" << endl;
            return false;
        }

        if (installFuseControlPanel(
                inventory, inventoryCount,
                objectives, score))
        {
            applyResourceDelta(
                energy, time,
                COST_ITEM_USE_ENERGY,
                COST_ITEM_USE_TIME
            );

            cout << "Fuse installed successfully!" << endl;
            return true;
        }

        cout << "Unable to install Fuse!" << endl;
        return false;
    }

    if (itemSymbol == ENT_ENERGY_PACK ||
        itemSymbol == ENT_EMERGENCY_TOOLKIT ||
        itemSymbol == ENT_OBSERVATION_TOKEN)
    {
        if (energy < -COST_ITEM_USE_ENERGY ||
            time < -COST_ITEM_USE_TIME)
        {
            cout << "Insufficient Energy or Time!" << endl;
            return false;
        }

        int bonus = 0;

        if (itemSymbol == ENT_ENERGY_PACK)
        {
            bonus = BONUS_ENERGY_PACK;
        }
        else if (itemSymbol == ENT_EMERGENCY_TOOLKIT)
        {
            bonus = BONUS_EMERGENCY_TOOLKIT;
        }
        else
        {
            bonus = BONUS_OBSERVATION_TOKEN;
        }

        applyResourceDelta(
            energy, time,
            COST_ITEM_USE_ENERGY,
            COST_ITEM_USE_TIME
        );

        applyResourceDelta(energy, time, bonus, 0);

        removeItem(inventory, inventoryCount, itemSymbol);

        cout << "Item used successfully!" << endl;
        return true;
    }

    if (itemSymbol == ENT_CABINET_TRAIN_KEY)
    {
        if (currentFloor != 5 || currentRoom != 2)
        {
            cout << "You must be at the Train Platform (F5-R2) to use the Train Key!" << endl;
            return false;
        }

        if (!objectives[OBJ_PASSENGER_RESCUED] || !objectives[OBJ_CAT_SECURED])
        {
            cout << "You cannot depart yet! Rescue the Passenger and Cat first." << endl;
            return false;
        }

        if (energy < -COST_ITEM_USE_ENERGY ||
            time < -COST_ITEM_USE_TIME)
        {
            cout << "Insufficient Energy or Time!" << endl;
            return false;
        }

        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);

        objectives[OBJ_TRAIN_PREPARED] = true;
        objectives[OBJ_MISSION_WON] = true;

        applyScoreDelta(score, SCORE_PREPARE_TRAIN);
        applyScoreDelta(score, SCORE_MISSION_VICTORY);

        removeItem(inventory, inventoryCount, ENT_CABINET_TRAIN_KEY);

        cout << "Train prepared and boarded! MISSION ACCOMPLISHED!" << endl;
        return true;
    }
    cout << "This item cannot be used directly!" << endl;
    return false;
}


bool handleUnlockCabinetCommand(
    const char* code,
    int currentFloor, int currentRoom,
    bool objectives[NUM_OBJECTIVES],
    int& score,
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int& entityCount)
{
    if (currentFloor != 5 || currentRoom != 2)
    {
        cout << "You must be at Floor 5, Room 2!" << endl;
        return false;
    }

    if (objectives[OBJ_CABINET_UNLOCKED])
    {
        cout << "Cabinet is already unlocked!" << endl;
        return false;
    }

    if (!verifyCabinetCode(code, objectives))
    {
        cout << "Incorrect code or missing clues!" << endl;
        return false;
    }

    if (entityCount >= MAX_ENTITIES_PER_ROOM)
    {
        cout << "Room is full. Cannot add the Train Key!" << endl;
        return false;
    }

    objectives[OBJ_CABINET_UNLOCKED] = true;

    applyScoreDelta(score, SCORE_CABINET_UNLOCK);

    roomEntities[currentFloor - 1]
                [currentRoom - 1][entityCount] = ENT_CABINET_TRAIN_KEY;

    entityCount++;

    cout << "Cabinet unlocked successfully!" << endl;

    return true;
}


bool checkEndConditions(
    int energy, int time,
    const bool objectives[NUM_OBJECTIVES])
{
    if (energy <= 0 || time <= 0)
    {
        return true;
    }

    if (objectives[OBJ_MISSION_WON] ||
        objectives[OBJ_MISSION_FAILED])
    {
        return true;
    }

    return false;
}


void runSimulation(
    int& playerFloor, int& playerRoom,
    int& energy, int& time, int& score,
    char inventory[MAX_INVENTORY_CAPACITY],
    int& inventoryCount,
    bool objectives[NUM_OBJECTIVES],
    int& emergencyTripsLeft,
    char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    if (!validateStartingRoom(playerFloor, playerRoom, horizontalConn))
    {
        int selectedFloor;
        int selectedRoom;

        cout << "\nSelect your starting floor (1-5): ";
        cin >> selectedFloor;

        cout << "Select your starting room (1-4): ";
        cin >> selectedRoom;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid starting location!" << endl;
            return;
        }

        if (!validateStartingRoom(selectedFloor, selectedRoom,
                                  horizontalConn))
        {
            cout << "Invalid starting room!" << endl;
            return;
        }

        playerFloor = selectedFloor;
        playerRoom = selectedRoom;
    }
    bool running = true;

    while (running)
    {
        clearScreen();

        printHeader("THE LAST TRAIN");

        renderDashboard(
            playerFloor, playerRoom,
            energy, time, score,
            inventory, inventoryCount,
            emergencyTripsLeft
        );

        renderAsciiBuilding(playerFloor, playerRoom);

        renderObjectivesChecklist(objectives);

        cout << "\n========== GAME MENU ==========\n";
        cout << "1. Move\n";
        cout << "2. Inspect Room\n";
        cout << "3. Collect Item\n";
        cout << "4. Use Item\n";
        cout << "5. Unlock Cabinet\n";
        cout << "6. Save Game\n";
        cout << "7. Load Game\n";
        cout << "8. Quit Game\n";
        cout << "===============================\n";

        int choice;

        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input!" << endl;
            continue;
        }

        switch (choice)
        {
            case 1:
            {
                int targetFloor;
                int targetRoom;

                cout << "Enter destination floor: ";
                cin >> targetFloor;

                cout << "Enter destination room: ";
                cin >> targetRoom;

                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid destination!" << endl;
                    break;
                }

                handleMoveCommand(
                    targetFloor, targetRoom,
                    playerFloor, playerRoom,
                    energy, time,
                    horizontalConn,
                    inventory, inventoryCount,
                    emergencyTripsLeft,
                    objectives[OBJ_LIFT2_ACTIVE]
                );

                break;
            }

            case 2:
            {
                handleInspectCommand(
                    playerFloor, playerRoom,
                    energy, time,
                    roomEntities,
                    entityCounts[playerFloor - 1][playerRoom - 1],
                    objectives, score
                );

                break;
            }

            case 3:
            {
                char itemSymbol;

                cout << "Enter item symbol to collect: ";
                cin >> itemSymbol;

                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid item symbol!" << endl;
                    break;
                }

                handleCollectCommand(
                    itemSymbol,
                    playerFloor, playerRoom,
                    energy, time, score,
                    roomEntities,
                    entityCounts[playerFloor - 1][playerRoom - 1],
                    inventory, inventoryCount,
                    objectives, emergencyTripsLeft
                );

                break;
            }

            case 4:
            {
                char itemSymbol;

                cout << "Enter item symbol to use: ";
                cin >> itemSymbol;

                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid item symbol!" << endl;
                    break;
                }

                handleUseCommand(
                    itemSymbol,
                    playerFloor, playerRoom,
                    energy, time, score,
                    inventory, inventoryCount,
                    objectives
                );

                break;
            }

            case 5:
            {
                char code[20];

                cout << "Enter cabinet code: ";
                cin >> code;

                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid code!" << endl;
                    break;
                }

                handleUnlockCabinetCommand(
                    code,
                    playerFloor, playerRoom,
                    objectives, score,
                    roomEntities,
                    entityCounts[playerFloor - 1][playerRoom - 1]
                );

                break;
            }

            case 6:
            {
                if (saveGameStateToFile(
                    "out/savegame.txt",
                    playerFloor, playerRoom,
                    energy, time, score,
                    inventory, inventoryCount,
                    objectives, emergencyTripsLeft,
                    roomEntities, entityCounts))
                {
                    cout << "Game saved successfully!" << endl;
                }
                else
                {
                    cout << "Unable to save game!" << endl;
                }

                break;
            }

            case 7:
            {
                if (loadGameStateFromFile(
                    "out/savegame.txt",
                    playerFloor, playerRoom,
                    energy, time, score,
                    inventory, inventoryCount,
                    objectives, emergencyTripsLeft,
                    roomEntities, entityCounts))
                {
                    cout << "Game loaded successfully!" << endl;
                }
                else
                {
                    cout << "Unable to load game!" << endl;
                }

                break;
            }

            case 8:
            {
                running = false;
                break;
            }

            default:
            {
                cout << "Invalid menu choice!" << endl;
                break;
            }
        }

        if (energy <= 0 || time <= 0)
        {
            objectives[OBJ_MISSION_FAILED] = true;
            running = false;
            cout << "\nMISSION FAILED!" << endl;
        }

        if (objectives[OBJ_MISSION_WON] ||
            objectives[OBJ_MISSION_FAILED])
        {
            running = false;
        }

        if (running)
        {
            cout << "\nPress Enter to continue...";
            cin.ignore(1000, '\n');
            cin.get();
        }
    }

    writeGameSummaryReport(
        "out/game_summary.txt",
        score, energy, time,
        objectives,
        objectives[OBJ_MISSION_WON]
    );
}
