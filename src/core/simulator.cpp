#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"

// Modular simulation loop using primitive variables
#include <iostream>
using namespace std;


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
             targetFloor == 1 && targetRoom == 1))
        {
            connType = 'S';
            connected = true;
        }
        else if ((currentFloor == 2 && currentRoom == 1 &&
                  targetFloor == 3 && targetRoom == 1) ||
                 (currentFloor == 3 && currentRoom == 1 &&
                  targetFloor == 2 && targetRoom == 1))
        {
            connType = 'S';
            connected = true;
        }
        else if ((currentFloor == 4 && currentRoom == 1 &&
                  targetFloor == 5 && targetRoom == 1) ||
                 (currentFloor == 5 && currentRoom == 1 &&
                  targetFloor == 4 && targetRoom == 1))
        {
            connType = 'S';
            connected = true;
        }
        else if (canUseLift1(currentFloor, targetFloor) &&
                 currentRoom == targetRoom &&
                 (currentRoom == 2 || currentRoom == 3))
        {
            connType = '1';
            connected = true;
        }
        else if ((currentFloor == 2 && currentRoom == 4 &&
                  targetFloor == 4 && targetRoom == 4) ||
                 (currentFloor == 4 && currentRoom == 4 &&
                  targetFloor == 2 && targetRoom == 4))
        {
            connType = '2';
            connected = true;
        }
        else if ((currentFloor == 4 && currentRoom == 4 &&
                  targetFloor == 5 && targetRoom == 4) ||
                 (currentFloor == 5 && currentRoom == 4 &&
                  targetFloor == 4 && targetRoom == 4))
        {
            connType = '2';
            connected = true;
        }

        if (connected && connType == '2' && !lift2Operational)
        {
            emergencyJourney = true;
        }
    }
    if (!connected)
    {
        cout << "No direct connection to this room!" << endl;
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
        energyCost = 3;
        timeCost = 2;
    }
    else if (connType == CONN_DOOR ||
             connType == CONN_LOCKED_DOOR ||
             connType == 'S')
    {
        energyCost = 2;
        timeCost = 1;
    }
    else if (connType == '1' || connType == '2')
    {
        energyCost = 4;
        timeCost = 3;
    }
    if (energy < energyCost || time < timeCost)
    {
        cout << "Insufficient Energy or Time!" << endl;
        return false;
    }
    applyResourceDelta(energy, time, -energyCost, -timeCost);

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
