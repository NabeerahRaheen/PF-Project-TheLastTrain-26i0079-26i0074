#include "simulator.h"
#include "level.h"
#include "logger.h"
#include "viewer_iface.h"
#include <iostream>
using namespace std;

int main() {
    // Player State Primitives
    int playerFloor = 1;
    int playerRoom = 1;
    int energy = INITIAL_ENERGY;
    int time = INITIAL_TIME;
    int score = INITIAL_SCORE;
    
    char inventory[MAX_INVENTORY_CAPACITY];
    int inventoryCount = 0;
    int emergencyTripsLeft = 0;

    // Objective State Booleans
    bool objectives[NUM_OBJECTIVES] = { false };

    // Building Connectivity & Entity Parallel Matrices
    char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1];
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR] = { 0 };

    const char* mapFile = "data/building.txt";
    const char* initStateFile = "data/initial-state.txt";

    if (!loadBuildingMap(mapFile, horizontalConn, roomEntities, entityCounts)) {
        cerr << "Error: Could not load " << mapFile << "\n";
        return 1;
    }

    if (!loadInitialState(initStateFile, playerFloor, playerRoom, energy, time, score,
                          inventory, inventoryCount, objectives, emergencyTripsLeft)) {
        cerr << "Error: Could not load " << initStateFile << "\n";
        return 1;
    }
        if (!validateStartingRoom(playerFloor, playerRoom, horizontalConn)) {
        cerr << "Error! the train (F5-R2) cannot be reached from this start room"<<endl;
        return 1;
    }

    cout << "===========================================\n";
    cout << " THE LAST TRAIN - SIMULATION INITIALIZED   \n";
    cout << "===========================================\n";

    runSimulation(playerFloor, playerRoom, energy, time, score,
                  inventory, inventoryCount, objectives, emergencyTripsLeft,
                  horizontalConn, roomEntities, entityCounts);
                      // Game is over (win, loss or quit): write the final session report
    writeGameSummaryReport("out/game_summary.txt",
                           score, energy, time,
                           objectives, objectives[OBJ_MISSION_WON]);
    cout << "Summary saved to out/game_summary.txt\n";
      saveGameStateToFile("out/savegame.txt",
                        playerFloor, playerRoom, energy, time, score,
                        inventory, inventoryCount, objectives, emergencyTripsLeft,
                        roomEntities, entityCounts);
    cout << "Game state saved to out/savegame.txt\n";

    return 0;
}  

 
