#include "logger.h"
#include "util.h"
#include<fstream>
#include<iostream>
using namespace std;

// File persistence for savegame.txt and game_summary.txt using primitive variables

void writeGameSummaryReport(const char* filename, 
int score, int remainingEnergy, int remainingTime,
const bool objectives[NUM_OBJECTIVES], bool victory)
{
ofstream summary(filename);
if(!summary.is_open())
  return;

if(victory == 1)
   summary<<"The Player is Victorious"<<endl;
else 
   summary<<"The Player has Lost"<<endl;

summary<<"Score is: "<<score<<endl;
summary<<"The Remaining Energy is: "<<remainingEnergy<<endl;
summary<<"The Remaining Time is: "<<remainingTime<<endl;

const char* obj_names[NUM_OBJECTIVES] = {"Collect Master Key", "Find Digit Clue 4", "Find Digit Clue 2", "Find Digit Clue 7", "Unlock Cabinet", "Find Train Key", "Collect Fuse", "Install Fuse", "Collect Lift Pass", "Activate Lift 2", "Rescue Passenger", "Collect Cat Carrier", "Secure Cat", "Prepare Train", "Mission Won", "Mission Failed"};
for(int i=0; i<NUM_OBJECTIVES;i++)
{
    if(objectives[i]==true)
    {
       summary<<obj_names[i]<<" : [X]"<<endl; 
    }
    else
    {
       summary<<obj_names[i]<<" : [ ]"<<endl; 
    }
}
summary.close();

}

bool saveGameStateToFile(const char* filename,
int playerFloor, int playerRoom, int energy, int time, int score, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])

{
ofstream save(filename);
if(!save.is_open())
  return false;
save<<"Player Floor is: "<<playerFloor<<endl;
save<<"Player Room is: "<<playerRoom<<endl;
save<<"Player Energy is: "<<energy<<endl;
save<<"Time Left is: "<<time<<endl;
save<<"Score is: "<<score<<endl;
save<<"Emergency Trips Left: "<<emergencyTripsLeft<<endl;

save <<"Inventory: "<<inventoryCount;
for(int i=0; i<inventoryCount; i++)
{
    save<<" "<<inventory[i]<<" ";
}
save<<endl;

save<<"Objectives";
for(int i=0;i<NUM_OBJECTIVES;i++)
{
    save<<" "<<objectives[i];
}
save<<endl;
save<<"Rooms"<<endl;
for(int i=0;i<NUM_FLOORS;i++)
{
    for(int j=0;j<ROOMS_PER_FLOOR;j++)
    {
     save<<entityCounts[i][j];
     for(int k=0;k<entityCounts[i][j];k++)
     {
         save<<" "<< roomEntities[i][j][k]; 
     }
     save<<endl;
}
}

save.close();
return true;
}

bool loadGameStateFromFile(const char* filename, int& playerFloor, int& playerRoom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft, char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])

{
ifstream load(filename);
if(!load.is_open())
  return false;

char box[MAX_NAME_LEN];

load>>box>>box>>box>>playerFloor;
load>>box>>box>>box>>playerRoom;
load>>box>>box>>box>>energy;
load>>box>>box>>box>>time;
load>>box>>box>>score;
load>>box>>box>>box>>emergencyTripsLeft;


int tempCount;
load>>box>>tempCount;
if(tempCount<0 || tempCount > MAX_INVENTORY_CAPACITY)
   return false;
inventoryCount = tempCount;
for(int i=0;i<inventoryCount;i++)
{
    load>>inventory[i];
}

load>>box;
for(int i=0;i<NUM_OBJECTIVES;i++)
{
    load>>objectives[i];
}

load>>box;
for(int i=0;i<NUM_FLOORS;i++)
{
    for(int j=0;j<ROOMS_PER_FLOOR;j++)
    {
        int tempRoom;
        load>>tempRoom;
        if(tempRoom<0 || tempRoom>MAX_ENTITIES_PER_ROOM)
           return false;
        entityCounts[i][j]=tempRoom;
        for(int k=0;k<entityCounts[i][j];k++)
        {
           load>>roomEntities[i][j][k]; 
        }
    }
}

if(load.fail())
   return false;
load.close();

return true;
}
