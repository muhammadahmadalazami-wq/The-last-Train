#include "switches.h"
#include "physics.h"
#include "util.h"
bool canUseLift1(int fromFloor,int toFloor)
{
    if(fromFloor==toFloor)
    {
        return false;
    }
    bool fromOk = fromFloor >= LIFT1_LOWEST_FLOOR && fromFloor <= LIFT1_HIGHEST_FLOOR;
    bool toOk = toFloor >= LIFT1_LOWEST_FLOOR && toFloor <= LIFT1_HIGHEST_FLOOR;
    return fromOk&&toOk;
}
bool isLift1Room(int floor,int room,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1])
{
  if(floor<1||floor>NUM_FLOORS||room<1||room>ROOMS_PER_FLOOR)
  {
      return false;
  }
  if(room>1&&horizontalConn[floor-1][room-2]==CONN_LIFT1)
  {
      return true;
  }
  if(room<ROOMS_PER_FLOOR&&horizontalConn[floor-1][room-1]==CONN_LIFT1)
  {
      return true;
  }
  return false;
}
bool isLift2Stop(int floor,int room)
{
  if(room!=LIFT2_ROOM)
  {
     return false;
  }
  for(int i=0;i<LIFT2_STOP_COUNT;i++)
  {
    if(LIFT2_FLOORS[i]==floor)
    {
    return true;
    }
  }
  return false;
}
bool isStairConnection(int fromF,int fromR,int toF,int toR)
{
    if(fromR != STAIR_ROOM || toR != STAIR_ROOM)
    {
    return false;
    }
    for(int i=0;i<STAIR_COUNT;i++)
    {
    int lower=STAIR_LOWER_FLOOR[i];
    if((fromF==lower&&toF==lower+1)||(fromF==lower+1&&toF==lower))
    {
    return true;
    }
    }
    return false;
}
bool canUseLift2(int fromFloor,int toFloor,bool lift2Operational,int emergencyTripsLeft)
{
    if(fromFloor==toFloor)
    {
      return false;
    }
    if(!isLift2Stop(fromFloor,LIFT2_ROOM)||!isLift2Stop(toFloor,LIFT2_ROOM))
    {
      return false;
    }
    return lift2Operational||emergencyTripsLeft > 0;
}
bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount)
{
  return hasItem(inventory,inventoryCount,ENT_MASTER_KEY);
}
bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,bool objectives[NUM_OBJECTIVES],int& score)
{
    if(objectives[OBJ_FUSE_INSTALLED])
    {
      return false;
    }
    if(!removeItem(inventory,inventoryCount,ENT_FUSE))
    {
      return false;
    }
    objectives[OBJ_FUSE_INSTALLED]=true;
    applyScoreDelta(score,SCORE_INSTALL_FUSE);
    return true;
}

// the code is accepted only after all three clue digits were found and it equals "427"
bool verifyCabinetCode(const char* enteredCode,const bool objectives[NUM_OBJECTIVES])
{
    if(enteredCode==nullptr)
    {
    return false;
    }
    if(!objectives[OBJ_CLUE_4]||!objectives[OBJ_CLUE_2]||!objectives[OBJ_CLUE_7])
    {
    return false;
    }
    return stringEquals(enteredCode,CABINET_CODE);
}
