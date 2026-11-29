#include "logger.h"
#include "util.h"

// File persistence for savegame.txt and game_summary.txt using primitive variables

#include<fstream>
using namespace std;


bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
                         
                         
ofstream outFile(filename);

if (!outFile.is_open()) {
    return false;
}

outFile<<playerFloor << " " << playerRoom << endl;
outFile<< energy << " " << time << " " << score << endl;
outFile<< inventoryCount << endl;
for (int i = 0; i < inventoryCount; i++) {
    outFile << inventory[i] << " ";
}
outFile << endl;

for(int i=0 ; i< NUM_OBJECTIVES ; i++){
outFile<< objectives [i]<<" ";
}
outFile<<endl;

outFile<<emergencyTripsLeft<<endl;

for (int f = 0; f < NUM_FLOORS; f++) {
    for (int r = 0; r < ROOMS_PER_FLOOR; r++) {

        outFile << entityCounts[f][r] << " ";

        for (int k = 0; k < entityCounts[f][r]; k++) {
            outFile << roomEntities[f][r][k] << " ";
        }

        outFile << endl;
    }
}

outFile.close();

if (outFile.fail()) {
    return false;
}

return true;
}

bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
                           
                           
ifstream inFile(filename);

if (!inFile.is_open()) {
    return false;
}

int tempPlayerFloor = 0;
int tempPlayerRoom = 0;
int tempEnergy = 0;
int tempTime = 0;
int tempScore = 0;

inFile >> tempPlayerFloor >> tempPlayerRoom;
inFile >> tempEnergy >> tempTime >> tempScore;

if (inFile.fail()) {
    inFile.close();
    return false;
}                           

int tempInventoryCount = 0;
char tempInventory[MAX_INVENTORY_CAPACITY] = {0};

inFile>>tempInventoryCount;

if (inFile.fail() ||
    tempInventoryCount < 0 ||
    tempInventoryCount > MAX_INVENTORY_CAPACITY) {
    inFile.close();
    return false;
}

for (int i = 0; i<tempInventoryCount; i++) {
    inFile>>tempInventory[i];
}

if (inFile.fail()) {
    inFile.close();
    return false;
}

bool tempObjectives[NUM_OBJECTIVES] = {false};

for (int i=0; i< NUM_OBJECTIVES; i++) {
    inFile>>tempObjectives[i];
}

int tempEmergencyTripsLeft = 0;

inFile>>tempEmergencyTripsLeft;

if (inFile.fail() ||
    tempEmergencyTripsLeft < 0 ||
    tempEmergencyTripsLeft > 3) {
    inFile.close();
    return false;
}
char tempRoomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM] = {0};
int tempEntityCounts[NUM_FLOORS][ROOMS_PER_FLOOR] = {0};

for (int f =0; f < NUM_FLOORS; f++) {
    for (int r = 0; r < ROOMS_PER_FLOOR; r++) {

        inFile>>tempEntityCounts[f][r];

        if (inFile.fail() ||
            tempEntityCounts[f][r] < 0 || 
            tempEntityCounts[f][r] > MAX_ENTITIES_PER_ROOM) {
            inFile.close();
            return false;
        }

        for (int k = 0; k < tempEntityCounts[f][r]; k++) {
            inFile>> tempRoomEntities[f][r][k];
        }

        if (inFile.fail()) {
            inFile.close();
            return false;
        }
    }
}

inFile.close();

if(tempPlayerFloor < 1 || tempPlayerFloor > NUM_FLOORS || 
     tempPlayerRoom < 1 || tempPlayerRoom > ROOMS_PER_FLOOR ||
       tempEnergy < 0 || tempEnergy > MAX_ENERGY ||
    tempTime < 0 || tempTime > MAX_TIME ||
    tempScore < 0 || tempScore > 520)
{ 
return false ; }


playerFloor = tempPlayerFloor;
playerRoom = tempPlayerRoom;
energy = tempEnergy;
time = tempTime;
score = tempScore;
inventoryCount = tempInventoryCount;
emergencyTripsLeft = tempEmergencyTripsLeft;

for(int i =0 ;i < MAX_INVENTORY_CAPACITY ; i++){
 if(i < tempInventoryCount){
  inventory[i] = tempInventory[i];
  }
  else 
  inventory[i] = ENT_NONE;
  
  }


for (int i = 0; i < NUM_OBJECTIVES; i++) {
    objectives[i] = tempObjectives[i];
}



for (int f= 0; f < NUM_FLOORS; f++) {
    for (int r= 0; r < ROOMS_PER_FLOOR; r++) {

        entityCounts[f][r] = tempEntityCounts[f][r];

        for (int k= 0; k < MAX_ENTITIES_PER_ROOM; k++) {
            if (k < tempEntityCounts[f][r]) {
                roomEntities[f][r][k] = tempRoomEntities[f][r][k];
            }
            else {
                roomEntities[f][r][k] = ENT_NONE;
            }
        }
    }
}

return true;

}



void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory){
 

    ofstream outFile(filename);

    if (!outFile.is_open()) {
        return;
    }

    outFile << "THE LAST TRAIN - GAME SUMMARY" << endl;
    outFile<<endl;
    
 if (victory) {
        outFile<< "Result : VICTORY" <<endl;
    }
    else {
        outFile<< "Result : DEFEAT" <<endl;
    }


 outFile<< "Score : " << score << "/520" <<endl;
    outFile << "Remaining Energy : " <<remainingEnergy<< endl;
    outFile << "Remaining Time : " << remainingTime <<endl;

    outFile<<endl;
    outFile << "Objectives (1 = Yes, 0 = No)" << endl;

    outFile << "Master Key Collected : " << objectives[OBJ_MASTER_KEY] <<endl;
    outFile << "Clue 4 Found : " << objectives[OBJ_CLUE_4] <<endl;
    outFile << "Clue 2 Found : " << objectives[OBJ_CLUE_2] <<endl;
    outFile << "Clue 7 Found : " << objectives[OBJ_CLUE_7] <<endl;
    outFile << "Cabinet Unlocked : " << objectives[OBJ_CABINET_UNLOCKED] <<endl;
    outFile << "Train Key Collected : " << objectives[OBJ_TRAIN_KEY] <<endl;
    outFile << "Fuse Collected : " << objectives[OBJ_FUSE_COLLECTED] <<endl;
    outFile << "Fuse Installed : " << objectives[OBJ_FUSE_INSTALLED] <<endl;
    outFile << "Lift Pass Collected : " << objectives[OBJ_LIFT_PASS] <<endl;
    outFile << "Lift 2 Active : " << objectives[OBJ_LIFT2_ACTIVE] <<endl;
    outFile << "Passenger Rescued : " << objectives[OBJ_PASSENGER_RESCUED] <<endl;
    outFile << "Cat Carrier Collected : " << objectives[OBJ_CAT_CARRIER] <<endl;
    outFile << "Cat Secured : " << objectives[OBJ_CAT_SECURED] << endl;
    outFile << "Train Prepared : " << objectives[OBJ_TRAIN_PREPARED] <<endl;
    outFile << "Mission Won : " << objectives[OBJ_MISSION_WON] <<endl;
    outFile << "Mission Failed : " << objectives[OBJ_MISSION_FAILED] <<endl;

    outFile.close();
}
























