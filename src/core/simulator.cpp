#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "level.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include <iostream>
#include <iomanip>
using namespace std;

bool handleMoveCommand(int targetFloor,int targetRoom,int& currentFloor,int& currentRoom,int& energy,int& time,
const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1],
const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount,
int& emergencyTripsLeft,bool lift2Operational)
{
if(targetFloor<1||targetFloor>NUM_FLOORS||targetRoom<1||targetRoom>ROOMS_PER_FLOOR)
{
cout<<"That room does not exist. Floors are 1-5 and rooms are 1-4."<<endl;
return false;
}
if(targetFloor==currentFloor&&targetRoom==currentRoom)
{
cout<<"You are already in this room."<<endl;
return false;
}
char connType=CONN_NONE;
if(!isDirectlyConnected(currentFloor,currentRoom,targetFloor,targetRoom,horizontalConn,connType))
{
if(connType==CONN_SOLID_WALL)
{
cout<<"A solid wall blocks the way. There is no passage here."<<endl;
}
else
{
cout<<"There is no direct way from here to F"<<targetFloor<<"-R"<<targetRoom<<"."<<endl;
}
return false;
}
if(connType==CONN_LIFT2&&!canUseLift2(currentFloor,targetFloor,lift2Operational,emergencyTripsLeft))
{
cout<<"Lift 2 has no power. Install the fuse and carry the Lift Pass,"<<endl;
cout<<"or use the Emergency Access Card (3 emergency trips)."<<endl;
return false;
}
if(!canTraverse(targetFloor,targetRoom,connType,inventory,inventoryCount,emergencyTripsLeft,lift2Operational))
{
if(connType==CONN_LOCKED_DOOR)
{
cout<<"The door is locked. You need the Master Key."<<endl;
}
else
{
cout<<"You cannot go that way."<<endl;
}
return false;
}

if(connType==CONN_WINDOW)
{
applyResourceDelta(energy,time,COST_MOVE_WINDOW_ENERGY,COST_MOVE_WINDOW_TIME);
}
else if(connType==CONN_LIFT1||connType==CONN_LIFT2)
{
applyResourceDelta(energy,time,COST_MOVE_LIFT_ENERGY,COST_MOVE_LIFT_TIME);
}
else
{
applyResourceDelta(energy,time,COST_MOVE_ORDINARY_ENERGY,COST_MOVE_ORDINARY_TIME);
}
if(connType==CONN_LIFT2&&!lift2Operational)
{
emergencyTripsLeft--;
cout<<"Emergency trip used. Emergency trips left: "<<emergencyTripsLeft<<endl;
}
currentFloor=targetFloor;
currentRoom=targetRoom;
cout<<"You went through the "<<getConnectionName(connType)<<" to F"<<currentFloor<<"-R"<<currentRoom<<" ("<<getRoomName(currentFloor,currentRoom)<<")."<<endl;
return true;
}

bool handleInspectCommand(int currentFloor,int currentRoom,int& energy,int& time,
const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int entityCount,
bool objectives[NUM_OBJECTIVES],int& score)
{
applyResourceDelta(energy,time,COST_INSPECT_ENERGY,COST_INSPECT_TIME);
renderRoomDetails(currentFloor,currentRoom,roomEntities,entityCount);
for(int i=0;i<entityCount&&i<MAX_ENTITIES_PER_ROOM;i++){
char symbol=roomEntities[currentFloor-1][currentRoom-1][i];
int clueIndex=-1;
if(symbol==ENT_CLUE_4)
{
clueIndex=OBJ_CLUE_4;
}
else if(symbol==ENT_CLUE_2)
{
clueIndex=OBJ_CLUE_2;
}
else if(symbol==ENT_CLUE_7)
{
clueIndex=OBJ_CLUE_7;
}
if(clueIndex!=-1&&!objectives[clueIndex])
{
objectives[clueIndex]=true;
applyScoreDelta(score,SCORE_CLUE_FOUND);
cout<<"You found a clue! The digit "<<symbol<<" is written here. (+"<<SCORE_CLUE_FOUND<<" points)"<<endl;
}
}
return true;
}

bool handleCollectCommand(char itemSymbol,int currentFloor,int currentRoom,
int& energy,int& time,int& score,
char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int& entityCount,
char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,
bool objectives[NUM_OBJECTIVES])
{

char* items=roomEntities[currentFloor-1][currentRoom-1];
int index=-1;
for(int i=0;i<entityCount&&i<MAX_ENTITIES_PER_ROOM;i++)
{
if(items[i]==itemSymbol)
{
index=i;
break;
}
}
if(index==-1)
{
cout<<"There is no "<<getEntityName(itemSymbol)<<" ["<<itemSymbol<<"] in this room."<<endl;
return false;
}

if(itemSymbol==ENT_CLUE_4||itemSymbol==ENT_CLUE_2||itemSymbol==ENT_CLUE_7)
{
cout<<"Clue digits are written on the wall. Use Inspect to read them."<<endl;
return false;
}
if(itemSymbol==ENT_CAT)
{
cout<<"The cat is scared. Use the Cat Carrier [@] here to secure it."<<endl;
return false;
}
if(itemSymbol==ENT_PASSENGER)
{
cout<<"The passenger is injured. Use the Medical Kit [%] here to help them."<<endl;
return false;
}
if(itemSymbol==ENT_CONTROL_PANEL)
{
cout<<"The Control Panel is fixed to the wall. Use the Fuse [*] here to install it."<<endl;
return false;
}
if(itemSymbol==ENT_CABINET_TRAIN_KEY&&!objectives[OBJ_CABINET_UNLOCKED])
{
cout<<"The cabinet is locked. Unlock it with the correct code first."<<endl;
return false;
}

bool usedAtOnce=(itemSymbol==ENT_ENERGY_PACK||itemSymbol==ENT_EMERGENCY_TOOLKIT||itemSymbol==ENT_OBSERVATION_TOKEN);
if(!usedAtOnce&&inventoryCount>=MAX_INVENTORY_CAPACITY){
cout<<"Your inventory is full."<<endl;
return false;
}

applyResourceDelta(energy,time,COST_ITEM_PICKUP_ENERGY,COST_ITEM_PICKUP_TIME);
if(itemSymbol==ENT_ENERGY_PACK)
{
applyResourceDelta(energy,time,BONUS_ENERGY_PACK,0);
cout<<"You used an Energy Pack. +"<<BONUS_ENERGY_PACK<<" Energy."<<endl;
}
else if(itemSymbol==ENT_EMERGENCY_TOOLKIT)
{
applyResourceDelta(energy,time,BONUS_EMERGENCY_TOOLKIT,0);
cout<<"You used the Emergency Toolkit. +"<<BONUS_EMERGENCY_TOOLKIT<<" Energy."<<endl;
}
else if(itemSymbol==ENT_OBSERVATION_TOKEN)
{
applyResourceDelta(energy,time,0,BONUS_OBSERVATION_TOKEN);
cout<<"You used the Observation Token. +"<<BONUS_OBSERVATION_TOKEN<<" Time."<<endl;
}
else
{
addItem(inventory,inventoryCount,itemSymbol);
if(itemSymbol==ENT_CABINET_TRAIN_KEY)
{
cout<<"You took the Train Key from the cabinet."<<endl;
}
else
{
cout<<"You picked up the "<<getEntityName(itemSymbol)<<"."<<endl;
}
}

if(itemSymbol==ENT_MASTER_KEY)
{
objectives[OBJ_MASTER_KEY]=true;
applyScoreDelta(score,SCORE_KEY_COLLECT);
}
else if(itemSymbol==ENT_FUSE)
{
objectives[OBJ_FUSE_COLLECTED]=true;
}
else if(itemSymbol==ENT_LIFT_PASS)
{
objectives[OBJ_LIFT_PASS]=true;
applyScoreDelta(score,SCORE_LIFT_PASS);
}
else if(itemSymbol==ENT_CAT_CARRIER)
{
objectives[OBJ_CAT_CARRIER]=true;
}
else if(itemSymbol==ENT_CABINET_TRAIN_KEY)
{
objectives[OBJ_TRAIN_KEY]=true;
applyScoreDelta(score,SCORE_TRAIN_KEY);
}

for(int i=index;i<entityCount-1;i++)
{
items[i]=items[i+1];
}
entityCount--;
items[entityCount]=ENT_NONE;
return true;
}

bool handleUseCommand(char itemSymbol,int currentFloor,int currentRoom,int& energy,int& time,int& score,
char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,
bool objectives[NUM_OBJECTIVES])
{
if(!hasItem(inventory,inventoryCount,itemSymbol))
{
cout<<"You do not have a "<<getEntityName(itemSymbol)<<" ["<<itemSymbol<<"]."<<endl;
return false;
}
bool success=false;
if(itemSymbol==ENT_FUSE)
{
if(currentFloor!=3||currentRoom!=4)
{
cout<<"The fuse goes into the Control Panel in the Control Room (F3-R4)."<<endl;
}
else if(installFuseControlPanel(inventory,inventoryCount,objectives,score))
{
cout<<"Fuse installed in the Control Panel! (+"<<SCORE_INSTALL_FUSE<<" points)"<<endl;
if(hasItem(inventory,inventoryCount,ENT_LIFT_PASS))
{
cout<<"With your Lift Pass, Lift 2 now works normally."<<endl;
}
else
{
cout<<"Lift 2 has power now. You still need the Lift Pass to use it."<<endl;
}
success=true;
}
}
else if(itemSymbol==ENT_MEDICAL_KIT)
{
if(currentFloor!=4||currentRoom!=1)
{
cout<<"The injured passenger is in the First Aid Station (F4-R1)."<<endl;
}
else
{
removeItem(inventory,inventoryCount,ENT_MEDICAL_KIT);
objectives[OBJ_PASSENGER_RESCUED]=true;
applyScoreDelta(score,SCORE_RESCUE_PASSENGER);
cout<<"You treated the passenger. They can walk to the train now! (+"<<SCORE_RESCUE_PASSENGER<<" points)"<<endl;
success=true;
}
}
else if(itemSymbol==ENT_CAT_CARRIER)
{
if(currentFloor!=3||currentRoom!=3)
{
cout<<"The cat is in the Animal Room (F3-R3)."<<endl;
}
else if(objectives[OBJ_CAT_SECURED])
{
cout<<"The cat is already safe in the carrier."<<endl;
}
else
{
objectives[OBJ_CAT_SECURED]=true;
applyScoreDelta(score,SCORE_SECURE_CAT);
cout<<"The cat is safe inside the Cat Carrier! (+"<<SCORE_SECURE_CAT<<" points)"<<endl;
success=true;
}
}
else if(itemSymbol==ENT_CABINET_TRAIN_KEY)
{
if(currentFloor!=5||currentRoom!=2)
{
cout<<"Use the Train Key on the Train Boarding Platform (F5-R2)."<<endl;
}
else if(!objectives[OBJ_PASSENGER_RESCUED]||!objectives[OBJ_CAT_SECURED])
{
cout<<"You cannot leave yet! Rescue the passenger and secure the cat first."<<endl;
}
else
{
objectives[OBJ_TRAIN_PREPARED]=true;
applyScoreDelta(score,SCORE_PREPARE_TRAIN);
objectives[OBJ_MISSION_WON]=true;
applyScoreDelta(score,SCORE_MISSION_VICTORY);
cout<<"The train starts! Everyone is on board. (+"<<SCORE_PREPARE_TRAIN<<" train, +"<<SCORE_MISSION_VICTORY<<" victory bonus)"<<endl;
success=true;
}
}
else if(itemSymbol==ENT_MASTER_KEY)
{
cout<<"The Master Key is used by itself when you move through the locked door (F3-R1 <-> F3-R2)."<<endl;
}
else if(itemSymbol==ENT_LIFT_PASS||itemSymbol==ENT_EMERGENCY_CARD)
{
cout<<"This is used by itself when you take Lift 2."<<endl;
}
else
{
cout<<"You cannot use that item."<<endl;
}
if(success)
{
applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
}
return success;
}

bool handleUnlockCabinetCommand(const char* code,int currentFloor,int currentRoom,
bool objectives[NUM_OBJECTIVES],int& score,
char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int& entityCount)
{
bool cabinetHere=false;
for(int i=0;i<entityCount&&i<MAX_ENTITIES_PER_ROOM;i++)
{
if(roomEntities[currentFloor-1][currentRoom-1][i]==ENT_CABINET_TRAIN_KEY)
{
cabinetHere=true;
}
}
if(!cabinetHere&&!objectives[OBJ_CABINET_UNLOCKED])
{
cout<<"There is no cabinet here. It is in the Security Room (F5-R1)."<<endl;
return false;
}
if(objectives[OBJ_CABINET_UNLOCKED])
{
cout<<"The cabinet is already unlocked."<<endl;
return false;
}
if(!objectives[OBJ_CLUE_4]||!objectives[OBJ_CLUE_2]||!objectives[OBJ_CLUE_7])
{
cout<<"You do not know the full code yet. Inspect rooms to find all three clue digits."<<endl;
return false;
}
if(!verifyCabinetCode(code,objectives))
{
cout<<"Wrong code. The cabinet stays locked."<<endl;
return false;
}
objectives[OBJ_CABINET_UNLOCKED]=true;
applyScoreDelta(score,SCORE_CABINET_UNLOCK);
cout<<"Click! The cabinet is open. (+"<<SCORE_CABINET_UNLOCK<<" points) Collect the Train Key [^]."<<endl;
return true;
}

bool checkEndConditions(int energy,int time,const bool objectives[NUM_OBJECTIVES])
{
if(objectives[OBJ_MISSION_WON])
{
return true;
}
return energy<=0||time<=0;
}

void removeEntityFromRoom(char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR],int floor,int room,char symbol)
{
char* items=roomEntities[floor-1][room-1];
int* count=&entityCounts[floor-1][room-1];
for(int i=0;i<*count;i++)
{
if(items[i]==symbol)
{
for(int j=i;j<*count-1;j++)
{
items[j]=items[j+1];
}
(*count)--;
items[*count]=ENT_NONE;
return;
}
}
}

void showExits(int floor,int room,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1])
{
cout<<" EXITS: ";
bool any=false;
for(int f=1;f<=NUM_FLOORS;f++)
{
for(int r=1;r<=ROOMS_PER_FLOOR;r++)
{
char type=CONN_NONE;
if(isDirectlyConnected(floor,room,f,r,horizontalConn,type))
{
if(any)
{
cout<<", ";
}
cout<<"F"<<f<<"-R"<<r<<" ("<<getConnectionName(type)<<")";
any=true;
}
}
}
if(!any)
{
cout<<"none";
}
cout<<endl;
}

void printMenu()
{
cout<<"1. Move                        2. Inspect room"<<endl;   
cout<<"3. Collect item                4. Use item"<<endl;
cout<<"5. Unlock cabinet              6. Show map"<<endl;  
cout<<"7. Show objectives             8. Save game"<<endl;
cout<<"9. Save and quit               0. Quit"<<endl;
cout<<"Choice: ";
}

void runSimulation(int& playerFloor,int& playerRoom,
int& energy,int& time,int& score,
char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,
bool objectives[NUM_OBJECTIVES],int& emergencyTripsLeft,
char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1],
char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
bool gameOver=checkEndConditions(energy,time,objectives);
bool quit=false;
while(!gameOver&&!quit)
{
bool lift2Operational=objectives[OBJ_FUSE_INSTALLED]&&hasItem(inventory,inventoryCount,ENT_LIFT_PASS);
objectives[OBJ_LIFT2_ACTIVE]=lift2Operational;
renderDashboard(playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,emergencyTripsLeft);
showExits(playerFloor,playerRoom,horizontalConn);
printMenu();
int choice=-1;
if(!readIntInput(choice))
{
if(cin.eof())
{
cout<<endl<<"No more input. The game is saved and closed."<<endl;
saveGameStateToFile(SAVE_FILE,playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives,emergencyTripsLeft,roomEntities,entityCounts);
quit=true;
}
else
{
cout<<"Please type a number from the menu."<<endl;
}
continue;
}
cout<<endl;
int& roomCount=entityCounts[playerFloor-1][playerRoom-1];
if(choice==1)
{
int f=0;
int r=0;
cout<<"Enter target floor and room (example: 2 1): ";
if(!readIntInput(f)||!readIntInput(r)){
cout<<"Please enter two numbers."<<endl;
continue;
}
int oldFloor=playerFloor;
int oldRoom=playerRoom;
if(handleMoveCommand(f,r,playerFloor,playerRoom,energy,time,horizontalConn,inventory,inventoryCount,emergencyTripsLeft,lift2Operational)){
char type=CONN_NONE;
isDirectlyConnected(oldFloor,oldRoom,playerFloor,playerRoom,horizontalConn,type);
logAction("MOVE",getConnectionName(type),playerFloor,playerRoom,energy,time,score);
}
}
else if(choice==2)
{
handleInspectCommand(playerFloor,playerRoom,energy,time,roomEntities,roomCount,objectives,score);
logAction("INSPECT",getRoomName(playerFloor,playerRoom),playerFloor,playerRoom,energy,time,score);
}
else if(choice==3)
{
char symbol=' ';
cout<<"Enter the item symbol to collect (example: <): ";
if(!(cin>>symbol))
{
continue;
}
if(handleCollectCommand(symbol,playerFloor,playerRoom,energy,time,score,roomEntities,roomCount,inventory,inventoryCount,objectives))
{
if(symbol==ENT_EMERGENCY_CARD)
{
emergencyTripsLeft=EMERGENCY_TRIPS;
cout<<"The card gives you "<<EMERGENCY_TRIPS<<" emergency trips on Lift 2."<<endl;
}
logAction("COLLECT",getEntityName(symbol),playerFloor,playerRoom,energy,time,score);
}
}
else if(choice==4)
{
char symbol=' ';
cout<<"Enter the item symbol to use (example: %): ";
if(!(cin>>symbol))
{
continue;
}
if(handleUseCommand(symbol,playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives))
{
if(symbol==ENT_CAT_CARRIER)
{
removeEntityFromRoom(roomEntities,entityCounts,playerFloor,playerRoom,ENT_CAT);
}
else if(symbol==ENT_MEDICAL_KIT)
{
removeEntityFromRoom(roomEntities,entityCounts,playerFloor,playerRoom,ENT_PASSENGER);
}
logAction("USE",getEntityName(symbol),playerFloor,playerRoom,energy,time,score);
}
}
else if(choice==5)
{
char code[MAX_NAME_LEN];
cout<<"Enter the cabinet code: ";

if(!(cin>>setw(MAX_NAME_LEN)>>code))
{
continue;
}
if(handleUnlockCabinetCommand(code,playerFloor,playerRoom,objectives,score,roomEntities,roomCount))
{
applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
logAction("UNLOCK","Cabinet",playerFloor,playerRoom,energy,time,score);
}
}
else if(choice==6)
{
renderAsciiBuilding(playerFloor,playerRoom);
}
else if(choice==7)
{
renderObjectivesChecklist(objectives);
}
else if(choice==8||choice==9)
{
if(saveGameStateToFile(SAVE_FILE,playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives,emergencyTripsLeft,roomEntities,entityCounts)){
cout<<"Game saved to "<<SAVE_FILE<<endl;
logAction("SAVE","Game saved",playerFloor,playerRoom,energy,time,score);
}
if(choice==9)
{
quit=true;
}
}
else if(choice==0)
{
cout<<"You left the game without saving."<<endl;
quit=true;
}
else
{
cout<<"Invalid choice. Please pick a number from the menu."<<endl;
}
gameOver=checkEndConditions(energy,time,objectives);
}
if(!gameOver)
{
return;
}

bool victory=objectives[OBJ_MISSION_WON];
if(!victory)
{
objectives[OBJ_MISSION_FAILED]=true;
}
renderDashboard(playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,emergencyTripsLeft);
if(victory)
{
printHeader("MISSION COMPLETE - THE LAST TRAIN HAS LEFT!");
logAction("VICTORY","Mission complete",playerFloor,playerRoom,energy,time,score);
}
else
{
printHeader("MISSION FAILED - YOU RAN OUT OF ENERGY OR TIME");
logAction("DEFEAT","Mission failed",playerFloor,playerRoom,energy,time,score);
}
cout<<"Final score: "<<score<<" / "<<MAX_POSSIBLE_SCORE<<endl;
writeGameSummaryReport(SUMMARY_FILE,score,energy,time,objectives,victory);
cout<<"Summary written to "<<SUMMARY_FILE<<endl;
}
