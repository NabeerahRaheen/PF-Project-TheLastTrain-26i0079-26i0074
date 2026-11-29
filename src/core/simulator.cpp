#include<iostream>
#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include"level.h"

using namespace std;

// Modular simulation loop using primitive variables
void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                   char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
                    char *arr=new char[MAX_LINE_LEN];//for comands
                    while(true){
                    renderDashboard(playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,emergencyTripsLeft);
                    renderRoomDetails(playerFloor, playerRoom, roomEntities, entityCounts[playerFloor-1][playerRoom-1]);
                    renderAsciiBuilding(playerFloor, playerRoom);
                    cout<<endl;
                    cin.getline(arr,MAX_LINE_LEN);
                    if(cin.fail()){
                        break;
                    }
                    trimWhitespace(arr);
                  if(arr[0]=='\0'){
                    continue;
                  }
                  int i=0;
                  while(arr[i]!=' ' && arr[i]!='\0'){
                    
                     i++;
                
                    
                  }
                   char* arg; 
                    if( arr[i]==' '){
                    arr[i]='\0';
                    arg=arr+i+1;
                    trimWhitespace(arg);
                     
                  }
                  else{
                    arg=arr + i;// brings the argument after command which user wants
                  }
                
                  if(stringEquals(arr,"quit")){
                    cout<<"Good BYE"<<endl;
                   
                    break;
                  }else if(stringEquals(arr,"move")){// command move 3 4 , 3 4 to int conversion
                
                    if(arg[0]>='0' && arg[0]<='9' && arg[2]>='0' && arg[2]<='9' && arg[1]==' ' && arg[3]=='\0'){
                    int tfloor=arg[0]-'0';
                    int troom=arg[2]-'0';
                    handleMoveCommand(tfloor,troom,playerFloor,playerRoom,energy,time,horizontalConn,inventory,inventoryCount,emergencyTripsLeft,objectives[OBJ_LIFT2_ACTIVE]);
                    
                    }else{
                        cout<<"wrong command or wrong formate="<<endl;
                        cout<<"example, move 3 4( to move to floor 3 and room 4)"<<endl;
                    }

                  }else if(stringEquals(arr,"inspect")){
                   handleInspectCommand(playerFloor,playerRoom,energy,time,roomEntities,entityCounts[playerFloor-1][playerRoom-1],objectives,score);
                    
                  }
                  
                  else if(stringEquals(arr,"collect")){
                    int count=0;
                    int i=0;
                    while(arg[i]!='\0'){
                      count++;
                      i++;
                    }
                    if(arg[0]=='\0' || count>1){
                      cout<<"wrong command formate! "<<endl;
                      cout<<"example formate, collect >"<<endl;
                    }else{
                      char entity= arg[0];
                      bool faah=handleCollectCommand(entity,playerFloor,playerRoom,energy,time,score,roomEntities,entityCounts[playerFloor-1][playerRoom-1],inventory,inventoryCount,objectives);
                      if(faah && entity==ENT_EMERGENCY_CARD){
                        emergencyTripsLeft=3;
                      }
                      
                    }
                  
                   }else if(stringEquals(arr,"use")){
                    int count=0;
                    int i=0;
                    while(arg[i]!='\0'){
                      count++;
                      i++;
                    }
                    if(arg[0]=='\0' || count>1){
                      cout<<"wrong command formate! "<<endl;
                      cout<<"example formate, use %"<<endl;
                    }else{
                      char item=arg[0];
                      handleUseCommand(item,playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives);
                    }
                   }
                   else if(stringEquals(arr,"unlock")){
                    if(arg[0]=='\0'){
                      cout<<"wrong command formate"<<endl;
                      cout<<"example formate ,unlock"<<endl;
                    }
                    else{
                      bool faah=handleUnlockCabinetCommand(arg,playerFloor,playerRoom,objectives,score,roomEntities,entityCounts[playerFloor-1][playerRoom-1]);
                      if(faah){
                        applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
                      }
                    }
                   }
                   else if(stringEquals(arr, "save"))
                   {
                    bool saved = saveGameStateToFile("out/savegame.txt", playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts);
                    if(saved == true)
                      cout<<"Game Data Saved"<<endl;
                    else
                      cout<<"Data could not be saved"<<endl;
                   }
                   else if(stringEquals(arr,"load"))
                   {
                    bool load = loadGameStateFromFile("out/savegame.txt", playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts);
                     if(load == true)
                      cout<<"Game Data Loaded"<<endl;
                    else
                      cout<<"Load Failed"<<endl;
                   }
                   else{
                    cout<<"unknown Command"<<endl;
                  }
                  if(checkEndConditions(energy,time,objectives)){
                    if(objectives[OBJ_TRAIN_PREPARED]){
                      objectives[OBJ_MISSION_WON]=true;
                      if(objectives[OBJ_CAT_SECURED] && objectives[OBJ_PASSENGER_RESCUED]){
                        applyScoreDelta(score,SCORE_MISSION_VICTORY);
                      }
                      cout<<"MIssion completed!"<<endl;
                    }
                    else{
                      objectives[OBJ_MISSION_FAILED]=true;
                      cout<<"mission failed! you are out of energy and time!"<<endl;
                    }
                    
                    renderObjectivesChecklist(objectives);
                    break;          
                   }
                  }
                  delete [] arr;
                  }
                 
                   
                   
                
                // 1st
                bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational){
                        char p=' ';//path type
                        if(!(isDirectlyConnected(currentFloor,currentRoom,targetFloor,targetRoom,horizontalConn,p))){
                            cout<<"no direct path"<<endl;
                            return false;
                        }
                        if(!(canTraverse(targetFloor,targetRoom,p,inventory,inventoryCount,emergencyTripsLeft,lift2Operational))){
                            if(p==CONN_LOCKED_DOOR){
                            cout<<"you can't pass, door is locked and you don't have master key"<<endl;
                            }else{
                            cout<<"you can't pass,lift 2 is not working."<<endl;
                            }
                            return false;
                        }
                        if(p== CONN_WINDOW){
                       applyResourceDelta(energy,time,COST_MOVE_WINDOW_ENERGY,COST_MOVE_WINDOW_TIME); 
                       }
                       else if(p==CONN_LIFT2 || p==CONN_LIFT1 ){
                        applyResourceDelta(energy,time,COST_MOVE_LIFT_ENERGY,COST_MOVE_LIFT_TIME);
                       }
                       else{
                        applyResourceDelta(energy,time,COST_MOVE_ORDINARY_ENERGY,COST_MOVE_ORDINARY_TIME);
                       }
                       if(p==CONN_LIFT2){
                        if(!lift2Operational){
                            emergencyTripsLeft--;
                        }
                       }
                       currentFloor=targetFloor;
                        currentRoom=targetRoom;
                        cout<<"you moved to room=" <<currentRoom<<"Floor= "<<currentFloor<<endl;
                        return true;

                       }
                       //2nd 
                       bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score){
                             applyResourceDelta(energy,time,COST_INSPECT_ENERGY,COST_INSPECT_TIME);
                             cout<<"look around!"<<endl;
                             if(entityCount==0){
                                cout<<"nothing found!"<<endl;
                             }
                             char item=' ';
                             for(int i=0;i<entityCount;i++){
                               item = roomEntities[currentFloor-1][currentRoom-1][i];// current floor less ( indexing)
                               cout<<item<<" = "<<getEntityName(item)<<endl;
                               if(item==ENT_CLUE_2 && objectives[OBJ_CLUE_2]==false){
                                    objectives[OBJ_CLUE_2]=true;
                                    applyScoreDelta(score,SCORE_CLUE_FOUND); //4 3
                                    cout<<"you found clue digit 2!"<<endl;
                               }
                               if(item==ENT_CLUE_4 && objectives[OBJ_CLUE_4]==false){
                                 objectives[OBJ_CLUE_4]=true;
                                    applyScoreDelta(score,SCORE_CLUE_FOUND); // 3-2
                                    cout<<"you found clue digit 4!"<<endl;
                               }
                               if(item==ENT_CLUE_7 && objectives[OBJ_CLUE_7]==false){
                                 objectives[OBJ_CLUE_7]=true;
                                    applyScoreDelta(score,SCORE_CLUE_FOUND);//5 1
                                    cout<<"you found clue digit 7!"<<endl;
                               }
                             }
                             return true;
                          }
                        bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES]){
                            char item=' ';
                            int ind=-1;
                            //check item not in room
                            for(int i=0;i<entityCount;i++){
                              item=  roomEntities[currentFloor-1][currentRoom-1][i];
                                if(item==itemSymbol){
                                    ind=i;
                                }
                           
                          }
                          if(ind==-1){
                            cout<<" item is not here"<<endl;
                            return false;
                          }
                          // check can player pick it
                          if(itemSymbol=='~' || itemSymbol=='!'||itemSymbol==';' || itemSymbol=='^' || itemSymbol== '4' || itemSymbol=='2'||itemSymbol=='7'){
                            cout<<"Item can not be picked up"<<endl;
                            return false;
                          }
                          // if inventory is full
                        if(inventoryCount>=MAX_INVENTORY_CAPACITY){
                            cout<<"nothing can be picked up,bag is full!"<<endl;
                            return false;
                        }
                    applyResourceDelta(energy,time,COST_ITEM_PICKUP_ENERGY,COST_ITEM_PICKUP_TIME);
                    if(ind!=-1){
                    entityCount--;
                    for(int i=ind;i<entityCount;i++){
                        roomEntities[currentFloor-1][currentRoom-1][i]=roomEntities[currentFloor-1][currentRoom-1][i+1];
                    }
                }
                switch(itemSymbol){
                    case ENT_ENERGY_PACK:
                    applyResourceDelta(energy,time,BONUS_ENERGY_PACK,0);
                    energy=clampInt(energy,0,MAX_ENERGY);
                    break;
                    case ENT_EMERGENCY_TOOLKIT:
                    
                    applyResourceDelta(energy,time,BONUS_EMERGENCY_TOOLKIT,0);
                    energy=clampInt(energy,0,MAX_ENERGY);
                    break;
                    case ENT_OBSERVATION_TOKEN:
                    applyResourceDelta(energy,time,0,BONUS_OBSERVATION_TOKEN);
                    time=clampInt(time,0,MAX_TIME);
                    
                    break;
                    case ENT_MASTER_KEY:
                    addItem(inventory,inventoryCount,ENT_MASTER_KEY);
                    applyScoreDelta(score,SCORE_KEY_COLLECT);
                    objectives[OBJ_MASTER_KEY]=true;
                    
                    break;
                    case ENT_LIFT_PASS:
                    addItem(inventory,inventoryCount,ENT_LIFT_PASS);
                     applyScoreDelta(score,SCORE_LIFT_PASS);

                    objectives[OBJ_LIFT_PASS]=true;
                    if(objectives[OBJ_FUSE_INSTALLED]){
                        objectives[OBJ_LIFT2_ACTIVE]=true;
                    }
                    break;
                    case ENT_FUSE:
                    addItem(inventory,inventoryCount,ENT_FUSE);
                    objectives[OBJ_FUSE_COLLECTED]=true;
                    break;
                    case ENT_CAT_CARRIER:
                    addItem(inventory,inventoryCount,ENT_CAT_CARRIER);
                    objectives[OBJ_CAT_CARRIER]=true;
                    break;
                    case ENT_MEDICAL_KIT:
                    addItem(inventory,inventoryCount,ENT_MEDICAL_KIT);
                    
                    break;
                    case ENT_EMERGENCY_CARD:
                    addItem(inventory,inventoryCount,ENT_EMERGENCY_CARD);
                    break;
                }
                cout<<"you successfully picked up "<<getEntityName(itemSymbol)<<endl;
                return true;
            }
            bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES]){
                        // Medical kit
                        if(itemSymbol==ENT_MEDICAL_KIT){
                          if(!(currentFloor==4 && currentRoom==1)){
                            cout<<"medical kit can be used in f4-R1"<<endl;
                            return false;
                          }else{
                            if(!hasItem(inventory,inventoryCount,ENT_MEDICAL_KIT)){
                              cout<<"you dont have medical kit";
                              return false;
                            }else if(objectives[OBJ_PASSENGER_RESCUED]){
                              cout<<"passenger already rescued"<<endl;
                              return false;
                            }else{
                              objectives[OBJ_PASSENGER_RESCUED]=true;
                              applyScoreDelta(score,SCORE_RESCUE_PASSENGER);
                              removeItem(inventory,inventoryCount,ENT_MEDICAL_KIT);
                              applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
                              cout<<"passenger is rescued ";
                              return true;
                            }
                          }
                        }// cat carrier
                        else if(itemSymbol==ENT_CAT_CARRIER){
                          if(!(currentFloor==3 && currentRoom==3)){
                            cout<<"cat carrier is only used in f3-r3"<<endl;
                            return false;
                          }else{
                            if(!hasItem(inventory,inventoryCount,ENT_CAT_CARRIER)){
                              cout<<"you dont have cat carrier";
                              return false;
                            }else if(objectives[OBJ_CAT_SECURED]){
                              cout<<"cat already rescued"<<endl;
                              return false;
                            }else{
                              objectives[OBJ_CAT_SECURED]=true;
                              applyScoreDelta(score,SCORE_SECURE_CAT);
                              removeItem(inventory,inventoryCount,ENT_CAT_CARRIER);
                              applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
                              cout<<"cat is rescued "<<endl;
                              return true;
                            }
                          }
                        }// fuse
                        else if(itemSymbol==ENT_FUSE){
                          if(!(currentFloor==3 && currentRoom==4)){
                            cout<<"fuse is only used in f3-r4"<<endl;
                            return false;
                          }else{
                            if(!(hasItem(inventory,inventoryCount,ENT_FUSE))){
                              cout<<"you dont have fuse"<<endl;
                              return 0;
                            }else if(objectives[OBJ_FUSE_INSTALLED]){
                              cout<<"fuse is already installed"<<endl;
                              return 0;
                            }else{
                              installFuseControlPanel(inventory,inventoryCount,objectives,score);
                              applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);

                              cout<<"fuse is installed successfully"<<endl;
                              return true;
                            }
                          }
                        }
                        // cabinet train
                        else if(itemSymbol==ENT_CABINET_TRAIN_KEY){
                          if(!(currentFloor==5 && currentRoom==2)){
                            cout<<"cabinate train key is only used in f5-r2"<<endl;
                            return false;
                          }else{
                            if(!(objectives[OBJ_TRAIN_KEY])){
                              cout<<"you dont have the cabinet key"<<endl;
                              return false;
                            }else if(objectives[OBJ_TRAIN_PREPARED]){
                              cout<<"train is already prepared"<<endl;
                              return false;
                            }else{
                              objectives[OBJ_TRAIN_PREPARED]=true;
                              applyScoreDelta(score,SCORE_PREPARE_TRAIN);
                             applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
                              cout<<"Train is prepared"<<endl;
                              return true;
                            }
                          }
                  
                          // none of the above items
                        }else{
                          cout<<"you cant use the item here"<<endl;
                          return false;
                        }
                      

                      }
                    bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount){
                                  if(!(currentFloor==5 && currentRoom==1)){
                                    cout<<"wrong room, cabinet in f5-r1"<<endl;
                                    return false;
                                  }
                                  if(objectives[OBJ_CABINET_UNLOCKED]){
                                    cout<<"cabinet already unlocked"<<endl;
                                    return false;
                                  }
                                  if(!(verifyCabinetCode(code,objectives))){
                                    cout<<"wrong code and clues"<<endl;
                                    return false;
                                  }
                                  objectives[OBJ_CABINET_UNLOCKED]=true;
                                  applyScoreDelta(score,SCORE_CABINET_UNLOCK);
                                  objectives[OBJ_TRAIN_KEY]=true;
                                  applyScoreDelta(score,SCORE_TRAIN_KEY);
                                  cout<<"successfully unlock the cabinet"<<endl;
                                  return true;
                                  (void)roomEntities;
                                  (void)entityCount;
                                  
                                }
                                bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]){
                                  if(energy<=0 || time<=0){
                                    return true;
                                  }
                                  if(objectives[OBJ_TRAIN_PREPARED]){
                                    return true;
                                  }
                                  return false;

                                }
