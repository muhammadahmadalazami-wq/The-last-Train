#include "logger.h"
#include "level.h"
#include "physics.h"
#include "util.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
using namespace std;

void startSessionLog()// clear pervious info from the file 
{
    ofstream file(LOG_FILE,ios::trunc);
    if(!file)
    {
       cout<<"Warning: could not create "<<LOG_FILE<<" (does the out folder exist?)"<<endl;
    return;
    }
    file.close();
}
void logAction(const char* action,const char* detail,int floor,int room, int energy,int time,int score) 
{
      ofstream file(LOG_FILE,ios::app);
      if(!file)
      {
        return;
      }
      file<<action<<" | "<<detail<<" | Room: F"<<floor<<"-R"<<room<<" | Energy: "<<energy<<" | Time: "<<time<<" | Score: "<<score <<endl;
      file.close();
}
bool saveGameStateToFile(const char* filename, int playerFloor,int playerRoom, int energy,int time,int score, const char inventory[MAX_INVENTORY_CAPACITY],
int inventoryCount,const bool objectives[NUM_OBJECTIVES],int emergencyTripsLeft,const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
  ofstream file(filename);
  if(!file)
  {
      cout<<"Error: could not write "<<filename<<endl;
      return false;
  }
  file<<"THE LAST TRAIN - SAVED GAME"<<endl;
  file<<"PLAYER_ROOM: F"<<playerFloor<<"-R"<<playerRoom<<endl;
  file<<"ENERGY: "<<energy<<endl;
  file<<"TIME: "<<time<<endl;
  file<<"SCORE: "<<score<<endl;
  file<<"EMERGENCY_TRIPS_LEFT: "<<emergencyTripsLeft<<endl;
  file<<"INVENTORY:";
  if(inventoryCount==0)
  {
    file<<" NONE";
  }
  for(int i=0;i<inventoryCount;i++)
  {
     file<<" "<<inventory[i];
  }
  file<<endl;
  file<<"OBJECTIVES:";
  for(int i=0;i<NUM_OBJECTIVES;i++)
  {
      file<<" "<<objectives[i];
  }
  file<<endl;
  for(int f=1;f<=NUM_FLOORS;f++)
  {
  for(int r=1;r<=ROOMS_PER_FLOOR;r++)
  {
      file<<"F"<<f<<"-R"<<r<<":";
      if(entityCounts[f-1][r-1]==0)
      {
          file<<" NONE";
      }
      for(int e=0;e<entityCounts[f-1][r-1];e++)
      {
      file<<" "<<roomEntities[f-1][r-1][e];
      }
          file<<endl;
      }
  }
  file.close();
  return true;
}

bool loadGameStateFromFile(const char* filename,int& playerFloor,int& playerRoom,int& energy,int& time,int& score,char inventory[MAX_INVENTORY_CAPACITY],
int& inventoryCount, bool objectives[NUM_OBJECTIVES],int& emergencyTripsLeft, char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
  ifstream file(filename);
  if(!file)
  {
    cout<<"Error: could not open "<<filename<<endl;
    return false;
  }
  int tFloor=0;
  int tRoom=0;
  int tEnergy=-1;
  int tTime=-1;
  int tScore=-1;
  int tTrips=-1;
  char tInventory[MAX_INVENTORY_CAPACITY];
  int tInvCount=0;
  bool tObjectives[NUM_OBJECTIVES];
  int tObjCount=0;
  char tEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
  int tCounts[NUM_FLOORS][ROOMS_PER_FLOOR];
  int roomLines=0;
  bool inventoryFound=false;
  bool ok=true;
  for(int i=0;i<MAX_INVENTORY_CAPACITY;i++)
  {
     tInventory[i]=ENT_NONE;
  }
  for(int i=0;i<NUM_OBJECTIVES;i++)
  {
     tObjectives[i]=false;
  }
  for(int f=0;f<NUM_FLOORS;f++)
  {
    for(int r=0;r<ROOMS_PER_FLOOR;r++)
    {
      tCounts[f][r]=0;
       for(int e=0;e<MAX_ENTITIES_PER_ROOM;e++)
       {
      tEntities[f][r][e]=ENT_NONE;
      }
    }
  }
  char line[MAX_LINE_LEN];
  char key[MAX_NAME_LEN];
  char value[MAX_LINE_LEN];
  while(ok&&file.getline(line,MAX_LINE_LEN))
  {
    if(!splitKeyValue(line,key,MAX_NAME_LEN,value,MAX_LINE_LEN))
    {
       continue;   // title line
    }
    int f=0;
    int r=0;
    if(stringEquals(key,"PLAYER_ROOM"))
    {
    if(!parseRoomLabel(value,tFloor,tRoom))
      {
        ok=false;
      }
    }
    else if(stringEquals(key,"ENERGY"))
    {
       tEnergy=atoi(value);
    }
    else if(stringEquals(key,"TIME"))
    {
      tTime=atoi(value);
    }
    else if(stringEquals(key,"SCORE"))
    {
      tScore=atoi(value);
    }
    else if(stringEquals(key,"EMERGENCY_TRIPS_LEFT"))
    {
      tTrips=atoi(value);
    }
    else if(stringEquals(key,"INVENTORY"))
    {
      inventoryFound=true;
      if(!stringEquals(value,"NONE"))
      {
          for(int i=0;value[i]!='\0';i++)
         {
             if(value[i]==' ')
             {
                continue;
             }
             if(stringEquals(getEntityName(value[i]),"Unknown")||!addItem(tInventory,tInvCount,value[i]))
            { 
              ok=false;
           }
        }
      }
    }
    else if(stringEquals(key,"OBJECTIVES"))
    {
        for(int i=0;value[i]!='\0';i++)
        {
           if(value[i]=='0'||value[i]=='1')
           {
             if(tObjCount>=NUM_OBJECTIVES)
            {
               ok=false;
               break;
            }
            tObjectives[tObjCount]=(value[i]=='1');
            tObjCount++;
          }
    }
    }
    else if(parseRoomLabel(key,f,r))
    {
        roomLines++;
         if(!stringEquals(value,"NONE"))
        {
            for(int i=0;value[i]!='\0';i++)
            {
              if(value[i]==' ')
              {
              continue;
              }
          if(stringEquals(getEntityName(value[i]),"Unknown")||tCounts[f-1][r-1]>=MAX_ENTITIES_PER_ROOM)
          {
             ok=false;
             break;
          }
          tEntities[f-1][r-1][tCounts[f-1][r-1]]=value[i];
          tCounts[f-1][r-1]++;
        }
      }
    }
  }
  file.close();
  if(tFloor==0||tEnergy<=0||tEnergy>MAX_ENERGY||tTime<=0||tTime>MAX_TIME)
  {
    ok=false;
  }
  if(tScore<0||tScore>MAX_POSSIBLE_SCORE||tTrips<0||tTrips>EMERGENCY_TRIPS)
  {
    ok=false;
  }
  if(!inventoryFound||tObjCount!=NUM_OBJECTIVES||roomLines!=TOTAL_ROOMS)
  {
      ok=false;
  }
  if(!ok)
  {
      cout<<"Error: "<<filename<<" is damaged or incomplete."<<endl;
      return false;
  }
  playerFloor=tFloor;
  playerRoom=tRoom;
  energy=tEnergy;
  time=tTime;
  score=tScore;
  emergencyTripsLeft=tTrips;
  inventoryCount=tInvCount;
  for(int i=0;i<MAX_INVENTORY_CAPACITY;i++)
  {
  inventory[i]=tInventory[i];
  }
  for(int i=0;i<NUM_OBJECTIVES;i++)
  {
  objectives[i]=tObjectives[i];
  }
  for(int f=0;f<NUM_FLOORS;f++)
  {
    for(int r=0;r<ROOMS_PER_FLOOR;r++)
    {
      entityCounts[f][r]=tCounts[f][r];
      for(int e=0;e<MAX_ENTITIES_PER_ROOM;e++)
      {
          roomEntities[f][r][e]=tEntities[f][r][e];
      }
    }
  }
  return true;
}

void writeChecklistLine(ofstream& file,bool done,const char* text,int points)
{
  if(done)
  {
    file<<"[X] ";
  }
  else
  {
    file<<"[ ] ";
  }
  file<<text<<" (+"<<points<<")"<<endl;
}

void writeGameSummaryReport(const char* filename, int score,int remainingEnergy,int remainingTime, const bool objectives[NUM_OBJECTIVES],bool victory)
{
  ofstream file(filename);
  if(!file)
  {
  cout<<"Error: could not write "<<filename<<endl;
  return;
  }
  file<<"=================================================="<<endl;
  file<<" THE LAST TRAIN - FINAL SESSION REPORT"<<endl;
  file<<"=================================================="<<endl;
  if(victory)
  {
  file<<"RESULT: VICTORY - the train left with everyone on board"<<endl;
  }
  else
  {
    file<<"RESULT: DEFEAT - ";
    if(remainingEnergy<=0&&remainingTime<=0)
    {
    file<<"Energy and Time both ran out"<<endl;
    }
    else if(remainingEnergy<=0)
    {
    file<<"Energy ran out"<<endl;
    }
    else
    {
    file<<"Time ran out"<<endl;
    }
  }
  file<<"FINAL SCORE: "<<score<<" / "<<MAX_POSSIBLE_SCORE<<endl;
  file<<"REMAINING ENERGY: "<<remainingEnergy<<" / "<<MAX_ENERGY<<endl;
  file<<"REMAINING TIME: "<<remainingTime<<" / "<<MAX_TIME<<endl;
  file<<endl;
  file<<"OBJECTIVE CHECKLIST"<<endl;
  writeChecklistLine(file,objectives[OBJ_MASTER_KEY],"Master Key Collected",SCORE_KEY_COLLECT);
  writeChecklistLine(file,objectives[OBJ_CLUE_4],"Clue Digit 4 Found",SCORE_CLUE_FOUND);
  writeChecklistLine(file,objectives[OBJ_CLUE_2],"Clue Digit 2 Found",SCORE_CLUE_FOUND);
  writeChecklistLine(file,objectives[OBJ_CLUE_7],"Clue Digit 7 Found",SCORE_CLUE_FOUND);
  writeChecklistLine(file,objectives[OBJ_CABINET_UNLOCKED],"Cabinet Unlocked (Code 427)",SCORE_CABINET_UNLOCK);
  writeChecklistLine(file,objectives[OBJ_TRAIN_KEY],"Train Key Acquired",SCORE_TRAIN_KEY);
  writeChecklistLine(file,objectives[OBJ_PASSENGER_RESCUED],"Passenger Rescued (F4-R1)",SCORE_RESCUE_PASSENGER);
  writeChecklistLine(file,objectives[OBJ_CAT_SECURED],"Cat Secured (F3-R3)",SCORE_SECURE_CAT);
  writeChecklistLine(file,objectives[OBJ_FUSE_INSTALLED],"Fuse Installed at Panel (F3-R4)",SCORE_INSTALL_FUSE);
  writeChecklistLine(file,objectives[OBJ_LIFT_PASS],"Lift Pass Collected (F3-R4)",SCORE_LIFT_PASS);
  writeChecklistLine(file,objectives[OBJ_TRAIN_PREPARED],"Train Prepared & Boarded (F5-R2)",SCORE_PREPARE_TRAIN);
  writeChecklistLine(file,objectives[OBJ_MISSION_WON],"Full Mission Victory Bonus",SCORE_MISSION_VICTORY);
  file<<endl;
  file<<"SESSION AUDIT (every successful action with resources after it)"<<endl;
  ifstream logFile(LOG_FILE);
  int step=0;
  if(logFile)
  {
    char line[MAX_LINE_LEN];
    while(logFile.getline(line,MAX_LINE_LEN))
    {
      step++;
      file<<step<<". "<<line<<endl;
    }
  logFile.close();
  }
  else
  {
    file<<"(session log not found)"<<endl;
  }
  file<<"TOTAL LOGGED ENTRIES: "<<step<<endl;
  file.close();
}
