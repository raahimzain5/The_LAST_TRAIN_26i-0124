#include "physics.h"
#include "util.h"

// Movement validation and resource adjustments without structures
bool isDirectlyConnected(int fromF, int fromR, int toF, int toR,
                         const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                         char& outConnType)
{
    outConnType = CONN_NONE;

    if ((fromF < 1 || fromF > NUM_FLOORS) ||
    (toF < 1 || toF > NUM_FLOORS) ||
    (fromR < 1 || fromR > ROOMS_PER_FLOOR) ||
    (toR < 1 || toR > ROOMS_PER_FLOOR))
{
    return false;
}
if (fromF != toF)
{
    return false;
}
if (!((fromR + 1 == toR) || (toR + 1 == fromR)))
{
    return false;
}
int row = fromF - 1;

int col;

if (fromR < toR)
{
    col = fromR - 1;
}
else
{
    col = toR - 1;
}

outConnType = horizontalConn[row][col];

return (outConnType == CONN_DOOR ||
        outConnType == CONN_WINDOW ||
        outConnType == CONN_LOCKED_DOOR);

}

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY],
             int inventoryCount, char itemSymbol)
{
    for (int i = 0; i < inventoryCount; i++)
    {
        if (inventory[i] == itemSymbol)
        {
            return true;
        }
    }

    return false;
}

bool canTraverse(int targetFloor, int targetRoom, char connType,
                 const char inventory[MAX_INVENTORY_CAPACITY],
                 int inventoryCount,
                 int emergencyTripsLeft, bool lift2Operational)
{
    if (targetFloor < 1 || targetFloor > NUM_FLOORS ||
        targetRoom < 1 || targetRoom > ROOMS_PER_FLOOR)
    {
        return false;
    }
    if (connType == CONN_DOOR)
    {
        return true;
    }
    if (connType == CONN_WINDOW)
    {
        return true;
    }
    if (connType == CONN_LOCKED_DOOR)
    {
        return hasItem(inventory, inventoryCount, ENT_MASTER_KEY);
    }
    if (connType == CONN_SOLID_WALL)
    {
        return false;
    }
    if (connType == 'S')
    {
        return true;
    }
    if (connType == '1')
    {
        return true;
    }
    if (connType == '2')
    {
        if (lift2Operational &&
            hasItem(inventory, inventoryCount, ENT_LIFT_PASS))
        {
            return true;
        }
        if (!lift2Operational &&
            hasItem(inventory, inventoryCount, ENT_EMERGENCY_CARD) &&
            emergencyTripsLeft > 0)
        {
            return true;
        }
        return false;
    }
    return false;
}
void applyResourceDelta(int& energy, int& time,
                        int deltaEnergy, int deltaTime)
{
    energy = energy + deltaEnergy;

    time = time + deltaTime;

    if (energy > MAX_ENERGY)
    {
        energy = MAX_ENERGY;
    }

    if (energy < 0)
    {
        energy = 0;
    }

    if (time > MAX_TIME)
    {
        time = MAX_TIME;
    }

    if (time < 0)
    {
        time = 0;
    }
}
void applyScoreDelta(int& score, int deltaScore)
{
    score = score + deltaScore;

}
bool addItem(char inventory[MAX_INVENTORY_CAPACITY],
             int& inventoryCount, char itemSymbol)
{
    if (inventoryCount >= MAX_INVENTORY_CAPACITY)
    {
        return false;
    }

    inventory[inventoryCount] = itemSymbol;

    inventoryCount++;

    return true;
}
bool removeItem(char inventory[MAX_INVENTORY_CAPACITY],
                int& inventoryCount, char itemSymbol){

    for (int i = 0; i < inventoryCount; i++)
    {
        if (inventory[i] == itemSymbol)
        {
            for (int j = i; j < inventoryCount - 1; j++)
            {
                inventory[j] = inventory[j + 1];
            }
            inventoryCount--;

            return true;
        }
    }
    return false;
}