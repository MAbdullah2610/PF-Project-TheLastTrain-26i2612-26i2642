#include "viewer_iface.h"
#include "util.h"
#include<iostream>
using namespace std;

// Terminal UI and dashboard rendering using primitive parameters


void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score,
                     const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                     int emergencyTripsLeft){
printHeader("The Last Train")  ;


cout<<"Player Floor : "<<playerFloor<<endl;
cout<<"Player Room : "<<playerRoom<<endl;
cout<<"Energy : "<<energy<<endl;
cout<<"Time : "<<time<<endl;
cout<<"Score : "<<score<<endl;
cout<<"Remaining Emergency Trips : "<<emergencyTripsLeft<<endl;
if(inventoryCount==0)
cout<<"Inventory : Empty"<<endl;
else
{ 
cout<<"Inventory : ";
for(int i=0;i<inventoryCount;i++){
cout<<inventory[i]<<"   ";}
cout<<endl;
}

}


void renderRoomDetails(int floor, int room,
                       const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int entityCount){
 cout<<"Floor: "<<floor<<endl;
cout<<"Room : "<<room<<endl;

if(entityCount==0){
cout<<"No entities in this room"<<endl;}
else{                       
cout<<"Entities : ";
for(int i=0;i<entityCount;i++){
cout<<roomEntities[floor-1][room-1][i]<<"   ";
}
cout<<endl;
}
 
                                              
}         

void renderAsciiBuilding(int playerFloor, int playerRoom){
cout<<"     R1  R2  R3  R4"<<endl;
for(int i=NUM_FLOORS; i>0; i-- ){
cout << "F" << i << "  ";
  for(int j=1;j<=ROOMS_PER_FLOOR ;j++){
  
  if((i==playerFloor)&&(j==playerRoom))
    { cout<<"[P] ";
    }
    else 
    cout<<"[ ] ";
}
cout<<endl;
}
cout<<"P = Your Position"<<endl;
}

void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]){
printHeader("Objectives");

 if(objectives[OBJ_MASTER_KEY]){
cout<<"[X] Master Key Collected"<<endl; 
}
else{
cout<<"[ ] Master Key Collected"<<endl;
}
if(objectives[OBJ_PASSENGER_RESCUED]){
cout<<"[X] Passenger Rescued"<<endl;
}
else{ 
cout<<"[ ] Passenger Rescued"<<endl;
}
if(objectives[OBJ_CAT_SECURED]){
cout<<"[X] Cat Secured"<<endl;
}
else{ 
cout<<"[ ] CAT Secured "<<endl;
}

if(objectives[OBJ_CLUE_4]){
cout<<"[X] Clue 4 FOUND"<<endl;
}
else {
cout<<"[ ] Clue 4 FOUND"<<endl;
}

if(objectives[OBJ_CLUE_2]){
cout<<"[X] Clue 2 FOUND"<<endl;
}
else{ 
cout<<"[ ] Clue 2 FOUND"<<endl;
}


if(objectives[OBJ_CLUE_7]){
cout<<"[X] Clue 7 FOUND"<<endl;
}
else{ 
cout<<"[ ] Clue 7 FOUND"<<endl;}


if (objectives[OBJ_CABINET_UNLOCKED]) {
 cout<< "[X] Cabinet Unlocked" <<endl;
}
else {
 cout<< "[ ] Cabinet Unlocked" <<endl;
}

if (objectives[OBJ_TRAIN_KEY]) {
 cout<< "[X] Train Key Collected" <<endl;
}
else {
 cout<< "[ ] Train Key Collected" <<endl;
}

if (objectives[OBJ_FUSE_COLLECTED]) {
 cout<< "[X] Fuse Collected" <<endl;
}
else {
 cout<< "[ ] Fuse Collected" <<endl;
}

if (objectives[OBJ_FUSE_INSTALLED]) {
 cout<< "[X] Fuse Installed" <<endl;
}
else {
cout<< "[ ] Fuse Installed" <<endl;
}

if (objectives[OBJ_LIFT_PASS]) {
 cout<< "[X] Lift Pass Collected" <<endl;
}
else {
 cout<< "[ ] Lift Pass Collected" <<endl;
}

if (objectives[OBJ_LIFT2_ACTIVE]) {
 cout<< "[X] Lift 2 Active" <<endl;
}
else {
 cout<< "[ ] Lift 2 Active" <<endl;
}

if (objectives[OBJ_CAT_CARRIER]) {
 cout<< "[X] Cat Carrier Collected" <<endl;
}
else {
  cout<< "[ ] Cat Carrier Collected" <<endl;
}

if (objectives[OBJ_TRAIN_PREPARED]) {
 cout<< "[X] Train Prepared" <<endl;
}
else {
 cout<< "[ ] Train Prepared" <<endl;
}

if (objectives[OBJ_MISSION_WON]) {
 cout<< "[X] Mission Won" <<endl;
}
else {
cout<< "[ ] Mission Won" <<endl;
}

if (objectives[OBJ_MISSION_FAILED]) {
 cout<< "Mission Failed: Yes" <<endl;
}
else {
cout<< "Mission Failed: No" <<endl;
}
}
