#include "physics.h"
#include "switches.h"
#include "util.h"

bool isDirectlyConnected(int fromF,int fromR,int toF,int toR, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char& outConnType)
{
    outConnType=CONN_NONE;
    if(fromF < 1|| fromF > NUM_FLOORS||toF < 1|| toF > NUM_FLOORS)
    {
        return false;
    }
    if(fromR < 1|| fromR>ROOMS_PER_FLOOR || toR <1 || toR > ROOMS_PER_FLOOR)
    {
        return false;
    }
    if(fromF == toF && fromR == toR)
    {
        return false;
    }
    if(fromF == toF && (toR-fromR ==1 || fromR - toR == 1))
    {
      int leftRoom = fromR;
      if(toR < leftRoom)
      {
          leftRoom = toR;
      }
      outConnType=horizontalConn[fromF-1][leftRoom-1];
      if(outConnType == CONN_DOOR||outConnType == CONN_WINDOW||outConnType == CONN_LOCKED_DOOR)
      {
        return true;
      }
      return false;  
    }
    if(isStairConnection(fromF,fromR,toF,toR))
    {
        outConnType = CONN_STAIRS;
        return true;
    }
    if(isLift1Room(fromF,fromR,horizontalConn)&&isLift1Room(toF,toR,horizontalConn)&&canUseLift1(fromF,toF))
    {
    outConnType = CONN_LIFT1;
    return true;
    }
    if(isLift2Stop(fromF,fromR)&&isLift2Stop(toF,toR)&&fromF!=toF){
    outConnType=CONN_LIFT2;
    return true;
    }
    return false;
}


bool canTraverse(int targetFloor,int targetRoom,char connType, const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount, int emergencyTripsLeft,bool lift2Operational)
{
    if(targetFloor<1||targetFloor>NUM_FLOORS||targetRoom<1||targetRoom>ROOMS_PER_FLOOR)
    {
        return false;
    }
    if(connType==CONN_DOOR||connType==CONN_WINDOW||connType==CONN_STAIRS||connType==CONN_LIFT1)
    {
       return true;
    }
    if(connType==CONN_LOCKED_DOOR)
    {
       return unlockFloor3Door(inventory,inventoryCount);
    }
    if(connType==CONN_LIFT2){
       return lift2Operational||emergencyTripsLeft>0;
    }
    return false;
}

void applyResourceDelta(int& energy,int& time,int deltaEnergy,int deltaTime)
{
    energy = clampInt(energy + deltaEnergy,0,MAX_ENERGY);
    time = clampInt(time +deltaTime,0,MAX_TIME);
}

void applyScoreDelta(int& score,int deltaScore)
{
    score=clampInt(score+deltaScore,0,MAX_POSSIBLE_SCORE);
}

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount,char itemSymbol)
{
    for(int i=0;i<inventoryCount&&i<MAX_INVENTORY_CAPACITY;i++)
    {
      if(inventory[i]==itemSymbol)
      {
        return true;
      }
    }
    return false;
}


bool addItem(char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,char itemSymbol)
{
  if(inventoryCount<0||inventoryCount>=MAX_INVENTORY_CAPACITY)
  {
  return false;
  }
  inventory[inventoryCount]=itemSymbol;
  inventoryCount++;
  return true;
}
bool removeItem(char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,char itemSymbol)
{
    int index=-1;
    for(int i=0;i<inventoryCount&&i<MAX_INVENTORY_CAPACITY;i++)
    {
       if(inventory[i]==itemSymbol)
        {
            index=i;
            break;
        }
    }
    if(index==-1)
    {
        return false;
    }
    for(int i=index;i<inventoryCount-1;i++)
    {
        inventory[i]=inventory[i+1];
    }
    inventoryCount--;
    inventory[inventoryCount]=ENT_NONE;
    return true;
}
