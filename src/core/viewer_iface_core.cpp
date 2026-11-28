#include "viewer_iface.h"
#include "level.h"
#include "util.h"
#include <iostream>
#include <fstream>
using namespace std;

void renderDashboard(int playerFloor,int playerRoom,int energy,int time,int score,const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount,int emergencyTripsLeft)
{
cout<<endl;
cout<<"--------------------------------------------------"<<endl;
cout<<" LOCATION : F"<<playerFloor<<"-R"<<playerRoom<<" ("<<getRoomName(playerFloor,playerRoom)<<")"<<endl;
cout<<" ENERGY   : "<<energy<<"/"<<MAX_ENERGY<<"\n   TIME: "<<time<<"/"<<MAX_TIME<<"\n   SCORE: "<<score<<"/"<<MAX_POSSIBLE_SCORE<<endl;
cout<<" LIFT 2 EMERGENCY TRIPS LEFT: "<<emergencyTripsLeft<<endl;
cout<<" INVENTORY: ";
if(inventoryCount==0)
{
cout<<"(empty)";
}
for(int i=0;i<inventoryCount;i++)
{
if(i>0)
{
cout<<", ";
}
if(inventory[i]==ENT_CABINET_TRAIN_KEY)
{
cout<<"["<<inventory[i]<<"] Train Key";
}
else
{
cout<<"["<<inventory[i]<<"] "<<getEntityName(inventory[i]);
}
}
cout<<endl;
cout<<"--------------------------------------------------"<<endl;
}

void renderRoomDetails(int floor,int room,const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCount)
{
cout<<"You look around F"<<floor<<"-R"<<room<<" ("<<getRoomName(floor,room)<<"):"<<endl;
if(entityCount==0)
{
cout<<"  The room is empty."<<endl;
return;
}
for(int i=0;i<entityCount&&i<MAX_ENTITIES_PER_ROOM;i++)
{
cout<<"  ["<<roomEntities[floor-1][room-1][i]<<"] "<<getEntityName(roomEntities[floor-1][room-1][i])<<endl;
}
}

void renderAsciiBuilding(int playerFloor,int playerRoom)
{
ifstream file(MAP_FILE);
if(!file){
cout<<"Error: could not open "<<MAP_FILE<<endl;
return;
}
char line[MAX_LINE_LEN];
while(file.getline(line,MAX_LINE_LEN))
{
if(isBlankLine(line))
{
break;
}
for(int i=0;line[i]!='\0';i++)
{
if(isRoomLabelAt(line,i)&&line[i+1]-'0'==playerFloor&&line[i+4]-'0'==playerRoom)
{

if(line[i+5]==' '&&line[i+6]==' '&&line[i+7]==' ')
{
line[i+7]='P';
}
}
}
cout<<line<<endl;
}
file.close();
if(playerFloor>0)
{
cout<<"P = You are here (F"<<playerFloor<<"-R"<<playerRoom<<")"<<endl;
}
cout<<"D=Door  W=Window  L=Locked door  #=Wall  L1/L2=Lifts  S1/S2/S3=Stairs"<<endl;
cout<<"(The drawing shows where items started. Use Inspect to see what is left in a room.)"<<endl;
}

void printObjectiveLine(bool done,const char* text)
{
if(done){
cout<<"  [X] ";
}else{
cout<<"  [ ] ";
}
cout<<text<<endl;
}

void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{
cout<<"OBJECTIVES:"<<endl;
printObjectiveLine(objectives[OBJ_MASTER_KEY],"Collect the Master Key (F1-R2)  +10");
printObjectiveLine(objectives[OBJ_CLUE_4],"Find Clue Digit 4 (inspect F3-R2)  +10");
printObjectiveLine(objectives[OBJ_CLUE_2],"Find Clue Digit 2 (inspect F4-R3)  +10");
printObjectiveLine(objectives[OBJ_CLUE_7],"Find Clue Digit 7 (inspect F5-R1)  +10");
printObjectiveLine(objectives[OBJ_CABINET_UNLOCKED],"Unlock the cabinet in F5-R1  +30");
printObjectiveLine(objectives[OBJ_TRAIN_KEY],"Collect the Train Key  +10");
printObjectiveLine(objectives[OBJ_PASSENGER_RESCUED],"Rescue the passenger in F4-R1 (needs Medical Kit)  +100");
printObjectiveLine(objectives[OBJ_CAT_SECURED],"Secure the cat in F3-R3 (needs Cat Carrier)  +100");
printObjectiveLine(objectives[OBJ_FUSE_INSTALLED],"Install the fuse in the Control Panel (F3-R4)  +20");
printObjectiveLine(objectives[OBJ_LIFT_PASS],"Collect the Lift Pass (F3-R4)  +20");
printObjectiveLine(objectives[OBJ_LIFT2_ACTIVE],"Lift 2 fully working (fuse installed + lift pass)");
printObjectiveLine(objectives[OBJ_TRAIN_PREPARED],"Prepare and board the train in F5-R2 (needs Train Key)  +100");
printObjectiveLine(objectives[OBJ_MISSION_WON],"Mission complete  +100");
}
