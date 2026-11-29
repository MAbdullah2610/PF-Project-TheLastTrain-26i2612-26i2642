
// Movement validation and resource adjustments without structures
#include "physics.h"
#include "switches.h"
#include "util.h"
#include <cstdlib>
using namespace std;
bool isDirectlyConnected(int fromF, int fromR, int toF, int toR,
                         const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                         char& outConnType)
{
 outConnType = CONN_NONE;
 if (fromF < 1 || fromF > NUM_FLOORS || toF < 1 || toF > NUM_FLOORS)
 {
  return false;
 }
 if (fromR < 1 || fromR > ROOMS_PER_FLOOR || toR < 1 || toR > ROOMS_PER_FLOOR)
 {
  return false;
 }
 if (fromF == toF && fromR == toR)
 {
  return false;
 }

 if (fromF == toF)
 {
int difference = fromR - toR;

if (difference < 0)
{
    difference = -difference;
}

if (difference != 1)
{
    return false;
}
  int fIdx;
  int leftRIdx;
  fIdx = fromF - 1;
 if (fromR < toR)
{
    leftRIdx = fromR - 1;
}
else
{
    leftRIdx = toR - 1;
}
  char conn;
  conn = horizontalConn[fIdx][leftRIdx];
  if (conn == CONN_DOOR || conn == CONN_WINDOW || conn == CONN_LOCKED_DOOR)
  {
   outConnType = conn;
   return true;
  }
  return false;
 }
 if (fromR == 1 && toR == 1)
 {
  bool s1;
  bool s2;
  bool s3;
  s1 = (fromF == 1 && toF == 2) || (fromF == 2 && toF == 1);
  s2 = (fromF == 2 && toF == 3) || (fromF == 3 && toF == 2);
  s3 = (fromF == 4 && toF == 5) || (fromF == 5 && toF == 4);
  if (s1 || s2 || s3)
  {
   outConnType = 'S';
   return true;
  }
 }
 if (canUseLift1(fromF, toF) &&
     (fromR == 2 || fromR == 3) && (toR == 2 || toR == 3))
 {
  outConnType = '1';
  return true;
 }
 if (fromR == 4 && toR == 4 &&
     (fromF == 2 || fromF == 4 || fromF == 5) &&
     (toF == 2 || toF == 4 || toF == 5))
 {
  outConnType = '2';
  return true;
 }
 return false;
}
bool canTraverse(int targetFloor, int targetRoom, char connType,
                 const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                 int emergencyTripsLeft, bool lift2Operational)
{
 if (targetFloor < 1 || targetFloor > NUM_FLOORS)
 {
  return false;
 }
 if (targetRoom < 1 || targetRoom > ROOMS_PER_FLOOR)
 {
  return false;
 }
 switch (connType)
 {
  case CONN_DOOR:
  case CONN_WINDOW:
  case 'S':
  case '1':
   return true;
  case CONN_LOCKED_DOOR:
   return unlockFloor3Door(inventory, inventoryCount);
  case '2':
  {
   if (targetFloor == 3)
   {
    return false;
   }
   bool normalReady;
   normalReady = lift2Operational && hasItem(inventory, inventoryCount, ENT_LIFT_PASS);
   if (normalReady)
   {
    return true;
   }
  if (lift2Operational)
{
    return false;
}

return emergencyTripsLeft > 0 &&
       hasItem(inventory, inventoryCount, ENT_EMERGENCY_CARD);
  }
  default:
   return false;
 }
}
void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime)
{
 energy = clampInt(energy + deltaEnergy, 0, MAX_ENERGY);
 time = clampInt(time + deltaTime, 0, MAX_TIME);
}
void applyScoreDelta(int& score, int deltaScore)
{
 score += deltaScore;
 if (score < 0)
 {
  score = 0;
 }
 if (score > 520)
{
    score = 520;
}
}
bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol)
{
 if (inventory == nullptr || inventoryCount <= 0)
 {
  return false;
 }
 int limit;
 limit = clampInt(inventoryCount, 0, MAX_INVENTORY_CAPACITY);
 int i;
 for (i = 0; i < limit; i++)
 {
  if (inventory[i] == itemSymbol)
  {
   return true;
  }
 }
 return false;
}
bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol)
{
 if (inventory == nullptr)
 {
  return false;
 }
 if (inventoryCount < 0 || inventoryCount >= MAX_INVENTORY_CAPACITY)
 {
  return false;
 }
 inventory[inventoryCount] = itemSymbol;
 inventoryCount = inventoryCount + 1;
 return true;
}
bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol)
{
 if (inventory == nullptr || inventoryCount <= 0)
 {
  return false;
 }
 int limit;
 limit = clampInt(inventoryCount, 0, MAX_INVENTORY_CAPACITY);
 int i;
 for (i = 0; i < limit; i++)
 {
  if (inventory[i] == itemSymbol)
  {
   int j;
   for (j = i; j < limit - 1; j++)
   {
    inventory[j] = inventory[j + 1];
   }
   inventory[limit - 1] = ENT_NONE;
   inventoryCount = limit - 1;
   return true;
  }
 }
 return false;
}

