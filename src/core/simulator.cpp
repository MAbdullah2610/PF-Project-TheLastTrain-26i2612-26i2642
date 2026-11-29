#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include<iostream>

using namespace std;
// Modular simulation loop using primitive variables




void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                   char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
                   
                   
bool running= true;
int choice =0;
   
while(running== true && checkEndConditions(energy,time,objectives) == false)
   {
                   
    renderDashboard(playerFloor, playerRoom,
                    energy, time, score,
                    inventory, inventoryCount,
                    emergencyTripsLeft);

    renderAsciiBuilding(playerFloor, playerRoom);

    renderRoomDetails(playerFloor, playerRoom, roomEntities,
        entityCounts[playerFloor - 1][playerRoom - 1]);

cout<< endl;
cout<< "===== GAME MENU =====" << endl;
cout<<  "CHOICE  |  ACTION "<<endl;
cout<< "1.       Move" << endl;
cout<< "2.       Inspect room" << endl;
cout<< "3.       Collect item" << endl;
cout<< "4.       Use item" << endl;
cout<< "5.       Unlock cabinet" << endl;
cout<< "6.       Show objectives" << endl;
cout<< "7.       Save game" << endl;
cout<< "8.       Load game" << endl;
cout<< "9.       Board train" << endl;
cout<< "0.        Quit" << endl;

cout << "Enter your choice: ";
cin>>choice;

if (!cin)
{
    cout<< "Invalid input. Run the game again using ./last_train." << endl;
    running = false;
    break;
}

if(choice < 0 || choice > 9)
{
    cout<< "Invalid choice. Choose from 0 to 9." << endl;
    continue;
}
else if (choice == 0)
{
    running = false;
}
else if (choice == 1)
{
    int targetFloor = 0;
    int targetRoom = 0;

    cout<< "Enter target floor and room: ";
    cin>> targetFloor >> targetRoom;

    if(!cin)
    {
        cout<< "Invalid input. Run the game again using ./last_train." <<endl;
        running = false;
        break;
    }

    handleMoveCommand(
        targetFloor, targetRoom, playerFloor, playerRoom,
        energy, time, horizontalConn,
        inventory, inventoryCount, emergencyTripsLeft,
        objectives[OBJ_LIFT2_ACTIVE]);
}
else if (choice == 2)
{
    handleInspectCommand(
        playerFloor, playerRoom, energy, time,
        roomEntities,
        entityCounts[playerFloor - 1][playerRoom - 1],
        objectives, score);
}
else if (choice == 3)
{
    char itemSymbol = ENT_NONE;

    cout<< "Enter the item symbol to collect: ";
    cin>> itemSymbol;

    if (!cin)
    {
        cout<< "Could not read the item symbol. Exiting." << endl;
        running = false;
        break;
    }

    bool collected = handleCollectCommand(
        itemSymbol, playerFloor, playerRoom,
        energy, time, score, roomEntities,
        entityCounts[playerFloor - 1][playerRoom - 1],
        inventory, inventoryCount, objectives);

    if (collected && itemSymbol == ENT_EMERGENCY_CARD &&
        objectives[OBJ_FUSE_INSTALLED] == false)
    {
        emergencyTripsLeft = 3;
    }
}
else if (choice == 4)
{
    char itemSymbol = ENT_NONE;

    cout<< "Enter the item symbol to use: ";
    cin>> itemSymbol;

    if (!cin)
    {
        cout<< "Could not read the item symbol. Exiting." << endl;
        running = false;
        break;
    }

    bool used = handleUseCommand(
        itemSymbol, playerFloor, playerRoom,
        energy, time, score,
        inventory, inventoryCount, objectives);

    // Remove the rescued passenger or cat from the room.
    if (used && (itemSymbol == ENT_MEDICAL_KIT ||
                 itemSymbol == ENT_CAT_CARRIER))
    {
        char rescuedSymbol = ENT_PASSENGER;

        if (itemSymbol == ENT_CAT_CARRIER)
        {
            rescuedSymbol = ENT_CAT;
        }

        int f = playerFloor - 1;
        int r = playerRoom - 1;

        for(int i = 0; i < entityCounts[f][r]; i++)
        {
            if(roomEntities[f][r][i] == rescuedSymbol)
            {
                for(int j = i; j < entityCounts[f][r] - 1; j++)
                {
                    roomEntities[f][r][j] =
                        roomEntities[f][r][j + 1];
                }

                entityCounts[f][r]--;
                roomEntities[f][r][entityCounts[f][r]] = ENT_NONE;
                break;
            }
        }
    }
}
else if (choice == 5)
{
    int enteredCode = 0;
    cout<< "Enter the three-digit cabinet code: ";
    cin>>enteredCode;

    if (!cin)
    {
        cout << "Invalid input. Run the game again using ./last_train." << endl;
        running = false;
        break;
    }

    if (enteredCode < 100 || enteredCode > 999)
    {
        cout<< "Enter a three-digit code." <<endl;
        continue;
    }

    // Convert the digits for the existing cabinet function.
    char code[4];

    code[0] = '0' + enteredCode / 100;
    code[1] = '0' + (enteredCode / 10) % 10;
    code[2] = '0' + enteredCode % 10;
    code[3] = '\0';

    bool unlocked = handleUnlockCabinetCommand(
        code, playerFloor, playerRoom, objectives, score,
        roomEntities,
        entityCounts[playerFloor - 1][playerRoom - 1]);

    if (unlocked){
        applyResourceDelta(energy, time,
            COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);

        // The cabinet gives the Train Key directly.
        if(addItem(inventory, inventoryCount, ENT_CABINET_TRAIN_KEY))
        {
            objectives[OBJ_TRAIN_KEY] = true;
            applyScoreDelta(score, SCORE_TRAIN_KEY);

            // Remove the cabinet / key from the room.
            int f = playerFloor - 1;
            int r = playerRoom - 1;

            for(int i = 0; i < entityCounts[f][r]; i++)
            {
                if (roomEntities[f][r][i] == ENT_CABINET_TRAIN_KEY)
                {
                    for (int j = i; j < entityCounts[f][r] - 1; j++)
                    {
                        roomEntities[f][r][j] = roomEntities[f][r][j + 1];
                    }

                    entityCounts[f][r]--;
                    roomEntities[f][r][entityCounts[f][r]] = ENT_NONE;
                    break;
                }
            }

            cout<<"Train Key added to the inventory! +10 points" <<endl;
        }
    }
}
else if (choice == 6)
{
    renderObjectivesChecklist(objectives);
}
else if (choice == 7)
{
    bool saved = saveGameStateToFile("./out/savegame.txt",
        playerFloor, playerRoom, energy, time, score,
        inventory, inventoryCount, objectives, emergencyTripsLeft,
        roomEntities, entityCounts);

    if(saved)
    {
        cout << "Game saved." << endl;
    }
    else
    {
        cout << "Could not save the game." << endl;
    }
}
else if (choice == 8)
{
    bool loaded = loadGameStateFromFile("./out/savegame.txt",
        playerFloor, playerRoom, energy, time, score,
        inventory, inventoryCount, objectives, emergencyTripsLeft,
        roomEntities, entityCounts);

    if (loaded)
    {
        cout << "Game loaded." <<endl;
    }
    else
    {
        cout<< "Could not load the game."<< endl;
    }
}
else if(choice == 9)
{
    if (playerFloor != 5 || playerRoom != 2)
    {
        cout << "Board the train at F5-R2." << endl;
    }
    else
    {
        bool missionReady = true;

        // Check the objectives before the mission-result flags.
        for (int i = 0; i < OBJ_MISSION_WON; i++)
        {
            if (objectives[i] == false)
            {
                missionReady = false;
                break;
            }
        }

        if (missionReady)
        {
            objectives[OBJ_MISSION_WON] = true;
            applyScoreDelta(score, SCORE_MISSION_VICTORY);

            cout<< "Train boarded. Mission won!" <<endl;
        }
        else
        {
            cout << "Complete the remaining objectives before boarding."<< endl;
        }
    }
}

}

if (energy <= 0 || time <= 0 || objectives[OBJ_MISSION_FAILED])
{
    objectives[OBJ_MISSION_WON] = false;
}

if (objectives[OBJ_MISSION_WON] == false)
{
    objectives[OBJ_MISSION_FAILED] = true;
}

renderDashboard(playerFloor, playerRoom, energy, time, score,
    inventory, inventoryCount, emergencyTripsLeft);

if (objectives[OBJ_MISSION_WON])
{
    cout << "MISSION WON" << endl;
}
else
{
    cout<< "MISSION ENDED" <<endl;
}

writeGameSummaryReport("./out/game_summary.txt",
    score, energy, time,
    objectives, objectives[OBJ_MISSION_WON]);

} 
 


bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational){
                       
   if (energy <= 0 || time <= 0)
    {
        cout<< "You have no energy or time left." <<endl;
        return false;
    }
char connType = CONN_NONE;
 
   if (!isDirectlyConnected(currentFloor, currentRoom,
                             targetFloor, targetRoom,
                             horizontalConn, connType))
    {
        cout<< "These rooms are not directly connected." <<endl;
        return false;
    }
                       
    if (connType == '2' && lift2Operational)
    {
        if (!hasItem(inventory, inventoryCount, ENT_LIFT_PASS))
        {
            cout<< "You need the Lift Pass." <<endl;
            return false;
        }
    }
// Check keys and emergency lift availability.
   if (!canTraverse(targetFloor, targetRoom, connType,
                     inventory, inventoryCount,
                     emergencyTripsLeft, lift2Operational))
    {
        cout<< "You cannot use this connection yet." <<endl;
        return false;
    }

 // Default cost for doors and stairs.
   int energyCost = 2;
    int timeCost = 1;

    if (connType == CONN_WINDOW)
    {
        energyCost = 3;
        timeCost = 2;
    }
    else if (connType == '1' || connType == '2')
    {
        energyCost = 4;
        timeCost = 3;
    }

    applyResourceDelta(energy, time, -energyCost, -timeCost);

    // Consume one emergency trip only before Lift 2 is repaired.
    if (connType == '2' && !lift2Operational)
    {
        emergencyTripsLeft--;
    }

 currentFloor = targetFloor;
 currentRoom = targetRoom;

 cout<< "Moved to F" <<currentFloor<< " R" << currentRoom <<endl;

    return true;
}

bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score){
                          

 if (energy <= 0 || time <= 0)
    {
        cout<< "You have no energy or time left." <<endl;
        return false;
    }
    
if(currentFloor < 1 || currentFloor > NUM_FLOORS ||
       currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR)
 {
  cout<< "Invalid Room"<<endl;
  
  return false;
  }

if(entityCount < 0 || entityCount > MAX_ENTITIES_PER_ROOM)
{
 cout<<" Invalid number of Room entitiies"<<endl;
return false ;
}

renderRoomDetails(currentFloor, currentRoom ,roomEntities, entityCount);

applyResourceDelta(energy,time, -1, -1);


for ( int i = 0 ; i < entityCount ; i++){

char itemSymbol = roomEntities[currentFloor-1][currentRoom-1][i];

if((itemSymbol == ENT_CLUE_4) && (!objectives[OBJ_CLUE_4]))
{  
   objectives[OBJ_CLUE_4] = true;
   
     applyScoreDelta(score,10);
     
    cout<<"Clue 4 found! +10 points"<<endl;
    }
    
 if((itemSymbol == ENT_CLUE_2) && (!objectives[OBJ_CLUE_2]))
{  
   objectives[OBJ_CLUE_2] = true;
   
     applyScoreDelta(score,10);
     
    cout<<"Clue 2 found! +10 points"<<endl;
 }
    
 if((itemSymbol == ENT_CLUE_7) && (!objectives[OBJ_CLUE_7]))
{  
   objectives[OBJ_CLUE_7] = true;
   
     applyScoreDelta(score,10);
     
    cout<<"Clue 7 found! +10 points"<<endl;
 }
 
}

return true;
}

bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR]  [MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES]){

if (energy <= 0 || time <= 0)
    {
        cout<< "You have no energy or time left." <<endl;
        return false;
    }
    
if(currentFloor < 1 || currentFloor > NUM_FLOORS ||
       currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR)
 {
  cout<< "Invalid Room"<<endl;
  
  return false;
  }

if(entityCount < 0 || entityCount > MAX_ENTITIES_PER_ROOM)
{
 cout<<" Invalid number of Room entitiies"<<endl;
 
return false ;
}

int itemIndex = -1;
for(int i = 0 ;i < entityCount ; i++){

    if(itemSymbol == roomEntities[currentFloor-1][currentRoom-1][i]){
     itemIndex = i;
     break ;
   }
}

if (itemIndex == -1){

cout<< "Item not found in this room." <<endl;
return false ;
}

if (inventoryCount < 0 ||
    inventoryCount >= MAX_INVENTORY_CAPACITY)
{
    cout << "Inventory is full or invalid." << endl;
    return false;
}

if (itemSymbol == ENT_CLUE_4 ||
    itemSymbol == ENT_CLUE_2 ||
    itemSymbol == ENT_CLUE_7 ||
    itemSymbol == ENT_PASSENGER ||
    itemSymbol == ENT_CAT ||
    itemSymbol == ENT_CONTROL_PANEL)
{
    cout<< "This entity cannot be collected directly." <<endl;
    return false;
}

if (itemSymbol == ENT_CABINET_TRAIN_KEY &&
    !objectives[OBJ_CABINET_UNLOCKED])
{
    cout<< "Unlock the cabinet first." <<endl;
    return false;
}



if(!addItem(inventory, inventoryCount, itemSymbol))
{
    cout<< "Could not collect this item." << endl;
    return false;
}

for (int i = itemIndex; i < entityCount - 1; i++)
{
    roomEntities[currentFloor - 1][currentRoom - 1][i] =
        roomEntities[currentFloor - 1][currentRoom - 1][i + 1];
}

entityCount--;

roomEntities[currentFloor - 1][currentRoom - 1][entityCount] = ENT_NONE;

applyResourceDelta(energy, time, -1, -1);

if (itemSymbol == ENT_ENERGY_PACK)
{
    applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);
    removeItem(inventory, inventoryCount, itemSymbol);
}
else if (itemSymbol == ENT_EMERGENCY_TOOLKIT)
{
    applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
    removeItem(inventory, inventoryCount, itemSymbol);
}
else if (itemSymbol == ENT_OBSERVATION_TOKEN)
{
    applyResourceDelta(energy, time, 0, BONUS_OBSERVATION_TOKEN);
    removeItem(inventory, inventoryCount, itemSymbol);
}

if((itemSymbol == ENT_MASTER_KEY) && (!objectives[OBJ_MASTER_KEY]))
 {
 
  objectives[OBJ_MASTER_KEY]= true;
   applyScoreDelta(score, 10);
 }


else if((itemSymbol == ENT_CABINET_TRAIN_KEY) && (!objectives[OBJ_TRAIN_KEY]))
 {
 
  objectives[OBJ_TRAIN_KEY]= true;
   applyScoreDelta(score, 10);
 }

 else if ((itemSymbol == ENT_FUSE) && (!objectives[OBJ_FUSE_COLLECTED]))
    {
        objectives[OBJ_FUSE_COLLECTED] = true;
    }


else if((itemSymbol == ENT_LIFT_PASS) && (!objectives[OBJ_LIFT_PASS]))
 {
 
  objectives[OBJ_LIFT_PASS]= true;
   applyScoreDelta(score, 20);
 }


else if((itemSymbol == ENT_CAT_CARRIER) && (!objectives[OBJ_CAT_CARRIER]))
 {
 
  objectives[OBJ_CAT_CARRIER]= true;
   
 }

cout<< " Collected : "<< itemSymbol<<  endl;

return true;

}




bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES]){
                      
 if (energy <= 0 || time <= 0)
    {
        cout<< "You have no energy or time left." <<endl;
        return false;
    }

if(currentFloor < 1 || currentFloor > NUM_FLOORS ||
       currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR)
 {
  cout<< "Invalid Room"<<endl;
  
  return false;
  }

if((inventoryCount < 0) || (inventoryCount > MAX_INVENTORY_CAPACITY)){
cout<<" Invalid number of Inventory count"<<endl;
return false;

}
 
 if(hasItem(inventory,inventoryCount,itemSymbol)== false){
   cout<<"You dont have this item"<<endl;
   
   return false;
 }



if(itemSymbol == ENT_FUSE){

   if(currentFloor != 3 || currentRoom != 4)
    {
        cout<< "Use the fuse at the control panel in F3-R4."<< endl;
        return false;
    }

    if (installFuseControlPanel(inventory, inventoryCount,
                               objectives, score) == false)
    {
        cout<< "Fuse cannot be installed." <<endl;
        return false;
    }

    applyResourceDelta(energy, time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);

    cout<< "Fuse installed. Lift 2 repaired." <<endl;

    return true;
}


else if(itemSymbol == ENT_MEDICAL_KIT){

   if(currentFloor != 4 || currentRoom != 1)
    {
        cout<< "Use the medical kit at the passenger in F4-R1."<< endl;
        return false;
    }
    
    if(objectives[OBJ_PASSENGER_RESCUED] ==true){
    
    cout<<"Passenger already rescued"<<endl;
    return false;
    }

    if (removeItem(inventory, inventoryCount,
                               itemSymbol) == false)
    {
        
        return false;
    }
    
    applyResourceDelta(energy, time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
    objectives[OBJ_PASSENGER_RESCUED]=true;
    applyScoreDelta(score,SCORE_RESCUE_PASSENGER);

    cout<< "Passenger rescued" <<endl;

    return true;
}

else if (itemSymbol == ENT_CAT_CARRIER)
{
    if(currentFloor != 3 || currentRoom != 3)
    {
        cout<< "Use the carrier at the cat in F3-R3." <<endl;
        return false;
    }

    if(objectives[OBJ_CAT_SECURED])
    {
        cout<< "Cat already secured." <<endl;
        return false;
    }

    if (removeItem(inventory, inventoryCount, itemSymbol) == false)
    {
        return false;
    }

    applyResourceDelta(energy, time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);

    objectives[OBJ_CAT_SECURED] = true;
    applyScoreDelta(score, SCORE_SECURE_CAT);

    cout<< "Cat secured!" <<endl;

    return true;
}

else if (itemSymbol == ENT_CABINET_TRAIN_KEY){

    if(objectives[OBJ_TRAIN_PREPARED])
    {
        cout<< "Train already prepared." <<endl;
        return false;
    }

       if(currentFloor != 5 || currentRoom != 2)
    {
        cout<< "Prepare the train at F5-R2." <<endl;
        return false;
    }
    
 

  applyResourceDelta(energy, time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
  objectives[OBJ_TRAIN_PREPARED] = true;
  applyScoreDelta(score, SCORE_PREPARE_TRAIN);
   cout<<"Train prepared"<<endl;

return true ;
}


cout<<"This item cannot be directly used"<<endl;
return false;
}


bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount)
{
 if(currentFloor != 5 || currentRoom != 1)
   {
     cout<< "The cabinet is in F5-R1." <<endl;
        return false;
    }

    if(objectives[OBJ_CABINET_UNLOCKED])
    {
        cout<< "Cabinet already unlocked." <<endl;
        return false;
    }

    if(entityCount < 0 || entityCount > MAX_ENTITIES_PER_ROOM)
    {
        cout<< "Invalid number of room entities." <<endl;
        return false;
    }

    bool cabinetFound = false;

    for(int i = 0; i < entityCount; i++)
    {
        if(roomEntities[currentFloor - 1][currentRoom - 1][i] == ENT_CABINET_TRAIN_KEY)
        {
            cabinetFound = true;
            break;
     }
    }

    if(cabinetFound == false)
    {
        cout<< "No cabinet in this room." <<endl;
        return false;
    }

    if (verifyCabinetCode(code, objectives) == false)
    {
        cout<< "Wrong code or missing clues." << endl;
        return false;
    }

    objectives[OBJ_CABINET_UNLOCKED] = true;
    applyScoreDelta(score, SCORE_CABINET_UNLOCK);

    cout<< "Cabinet unlocked." <<endl;
 return true;
}



bool checkEndConditions(int energy, int time,
                        const bool objectives[NUM_OBJECTIVES])
{
    if(energy <= 0 || time <= 0 ||
        objectives[OBJ_MISSION_WON] ||
        objectives[OBJ_MISSION_FAILED])
    {
     return true;
    }

 return false;
}















