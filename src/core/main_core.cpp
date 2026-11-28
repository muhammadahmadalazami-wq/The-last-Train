#include "simulator.h"
#include "level.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include <iostream>
using namespace std;

bool chooseStartRoom(int& playerFloor,int& playerRoom,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1])
{
while(true)
{
int f=0;
int r=0;
cout<<"Choose your starting room. Enter floor (1-5) and room (1-4), example 4 2: ";
if(!readIntInput(f)||!readIntInput(r))
{
if(cin.eof())
{
return false;
}
cout<<"Please enter two numbers."<<endl;
continue;
}
if(validateStartingRoom(f,r,horizontalConn))
{
playerFloor=f;
playerRoom=r;
return true;
}
}
}

int main()
{
int playerFloor=1;
int playerRoom=1;
int energy=INITIAL_ENERGY;
int time=INITIAL_TIME;
int score=INITIAL_SCORE;
char inventory[MAX_INVENTORY_CAPACITY];
int inventoryCount=0;
int emergencyTripsLeft=0;

bool objectives[NUM_OBJECTIVES]={false};

char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1];
char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]={{0}};
if(!loadBuildingMap(MAP_FILE,horizontalConn,roomEntities,entityCounts))
{
cout<<"Error: Could not load "<<MAP_FILE<<endl;
return 1;
}
if(!loadInitialState(INITIAL_STATE_FILE,playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives,emergencyTripsLeft))
{
cout<<"Error: Could not load "<<INITIAL_STATE_FILE<<endl;
return 1;
}
printHeader("THE LAST TRAIN - SIMULATION INITIALIZED");
cout<<"Rescue the injured passenger and the cat, find the Train Key,"<<endl;
cout<<"and board the last train before your Energy or Time runs out."<<endl;
int choice=-1;
while(choice!=0&&choice!=1&&choice!=2)
{
cout<<"1. Start a new game"<<endl;
cout<<"2. Load saved game"<<endl;
cout<<"0. Exit"<<endl;
cout<<"Choice: ";
if(!readIntInput(choice))
{
if(cin.eof())
{
choice=0;
}
else
{
cout<<"Please type 0, 1 or 2."<<endl;
}
}
else if(choice!=0&&choice!=1&&choice!=2)
{
cout<<"Please type 0, 1 or 2."<<endl;
}
}
if(choice==2)
{
if(loadGameStateFromFile(SAVE_FILE,playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives,emergencyTripsLeft,roomEntities,entityCounts)){
cout<<"Saved game loaded."<<endl;
logAction("LOAD","Game loaded",playerFloor,playerRoom,energy,time,score);
}
else
{
cout<<"Starting a new game instead."<<endl;
choice=1;
}
}
if(choice==1)
{
startSessionLog();
renderAsciiBuilding(0,0);

if(playerFloor==0||!validateStartingRoom(playerFloor,playerRoom,horizontalConn))
{
if(!chooseStartRoom(playerFloor,playerRoom,horizontalConn))
{
cout<<"No start room was chosen. Goodbye!"<<endl;
return 0;
}
}
cout<<"You start in F"<<playerFloor<<"-R"<<playerRoom<<" ("<<getRoomName(playerFloor,playerRoom)<<")."<<endl;
logAction("START",getRoomName(playerFloor,playerRoom),playerFloor,playerRoom,energy,time,score);
}
if(choice==0)
{
cout<<"Goodbye!"<<endl;
return 0;
}
runSimulation(playerFloor,playerRoom,energy,time,score,
inventory,inventoryCount,objectives,emergencyTripsLeft,
horizontalConn,roomEntities,entityCounts);
return 0;
}
