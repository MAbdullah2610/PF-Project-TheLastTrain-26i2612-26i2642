#include "level.h"
#include "util.h"
#include <fstream>
#include <cstring>
#include <cstdlib>
using namespace std;

bool isKnownEntitySymbol(char ch)
{
 if (ch == ENT_MASTER_KEY || ch == ENT_ENERGY_PACK || ch == ENT_EMERGENCY_TOOLKIT ||
     ch == ENT_CLUE_4 || ch == ENT_FUSE || ch == ENT_CAT ||
     ch == ENT_CONTROL_PANEL || ch == ENT_LIFT_PASS || ch == ENT_PASSENGER ||
     ch == ENT_MEDICAL_KIT || ch == ENT_EMERGENCY_CARD || ch == ENT_CLUE_2 ||
     ch == ENT_CLUE_7 || ch == ENT_CABINET_TRAIN_KEY || ch == ENT_CAT_CARRIER ||
     ch == ENT_OBSERVATION_TOKEN)
 {
  return true;
 }
 return false;
}

void addRoomEntitySafe(char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR],
                       int fIdx, int rIdx, char sym)
{
 if (fIdx >= 0 && fIdx < NUM_FLOORS && rIdx >= 0 && rIdx < ROOMS_PER_FLOOR)
 {
  int count;
  count = entityCounts[fIdx][rIdx];

  if (count < MAX_ENTITIES_PER_ROOM)
  {
   roomEntities[fIdx][rIdx][count] = sym;
   entityCounts[fIdx][rIdx] = count + 1;
  }
 }
}

bool loadBuildingMap(const char* filename,
                     char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                     char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                     int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
 if (filename == nullptr)
 {
  return false;
 }

 ifstream inFile(filename);

 if (!inFile.is_open())
 {
  return false;
 }

 int f;

 for (f = 0; f < NUM_FLOORS; f++)
 {
  int c;

  for (c = 0; c < ROOMS_PER_FLOOR - 1; c++)
  {
   horizontalConn[f][c] = CONN_NONE;
  }

  int r;

  for (r = 0; r < ROOMS_PER_FLOOR; r++)
  {
   entityCounts[f][r] = 0;

   int k;

   for (k = 0; k < MAX_ENTITIES_PER_ROOM; k++)
   {
    roomEntities[f][r][k] = ENT_NONE;
   }
  }
 }

 char line[MAX_LINE_LEN];

 int activeFloorIdx;
 activeFloorIdx = -1;

 int roomColStart[ROOMS_PER_FLOOR];
 int roomColEnd[ROOMS_PER_FLOOR];

 bool floorHeaderLoaded[NUM_FLOORS];

 int idx;

 for (idx = 0; idx < ROOMS_PER_FLOOR; idx++)
 {
  roomColStart[idx] = -1;
  roomColEnd[idx] = -1;
 }

 for (f = 0; f < NUM_FLOORS; f++)
 {
  floorHeaderLoaded[f] = false;
 }

 while (inFile.getline(line, MAX_LINE_LEN))
 {
  if (strncmp(line, "OBJECTS:", 8) == 0)
  {
   break;
  }

  int detectedFloor;
  detectedFloor = -1;

  int tempStart[ROOMS_PER_FLOOR];

  for (idx = 0; idx < ROOMS_PER_FLOOR; idx++)
  {
   tempStart[idx] = -1;
  }

  int len;
  len = 0;

  while (line[len] != '\0')
  {
   len++;
  }

  int i;

  for (i = 0; i + 4 < len; i++)
  {
   if (line[i] == 'F' && line[i + 2] == '-' && line[i + 3] == 'R' &&
       line[i + 1] >= '1' && line[i + 1] <= '5' &&
       line[i + 4] >= '1' && line[i + 4] <= '4')
   {
    int fNum;
    int rNum;

    fNum = line[i + 1] - '0';
    rNum = line[i + 4] - '0';

    if (detectedFloor == -1)
    {
     detectedFloor = fNum;
    }

    if (detectedFloor == fNum && rNum >= 1 && rNum <= ROOMS_PER_FLOOR)
    {
     tempStart[rNum - 1] = i;
    }
   }
  }

  if (detectedFloor >= 1 && detectedFloor <= NUM_FLOORS &&
      tempStart[0] != -1 && tempStart[1] != -1 &&
      tempStart[2] != -1 && tempStart[3] != -1)
  {
   activeFloorIdx = detectedFloor - 1;
   floorHeaderLoaded[activeFloorIdx] = true;

   int r;

   for (r = 0; r < ROOMS_PER_FLOOR; r++)
   {
    roomColStart[r] = tempStart[r];
   }

   for (r = 0; r < ROOMS_PER_FLOOR - 1; r++)
   {
    int scanBegin;
    int scanEnd;

    scanBegin = roomColStart[r] + 5;
    scanEnd = roomColStart[r + 1];

    char conn;
    conn = CONN_NONE;

    int c;

    for (c = scanBegin; c < scanEnd; c++)
    {
     if (line[c] == CONN_LOCKED_DOOR &&
         c + 1 < scanEnd && line[c + 1] == '1')
     {
      conn = '1';
      break;
     }

     if (line[c] == CONN_DOOR || line[c] == CONN_WINDOW ||
         line[c] == CONN_LOCKED_DOOR || line[c] == CONN_SOLID_WALL)
     {
      conn = line[c];
      break;
     }
    }

    horizontalConn[activeFloorIdx][r] = conn;
    roomColEnd[r] = scanEnd - 1;
   }

   int rightBound;
   rightBound = len - 1;

   int c;

   for (c = roomColStart[ROOMS_PER_FLOOR - 1] + 5; c < len; c++)
   {
    if (line[c] == '|')
    {
     rightBound = c - 1;
     break;
    }
   }

   roomColEnd[ROOMS_PER_FLOOR - 1] = rightBound;
  }
  else if (activeFloorIdx >= 0 && activeFloorIdx < NUM_FLOORS)
  {
   bool isBorder;
   isBorder = false;

   int c;

   for (c = 0; c < len; c++)
   {
    if (line[c] == '+')
    {
     isBorder = true;
     break;
    }
   }

   if (isBorder)
   {
    activeFloorIdx = -1;
    continue;
   }

   int r;

   for (r = 0; r < ROOMS_PER_FLOOR; r++)
   {
    int cStart;
    int cEnd;

    cStart = roomColStart[r];
    cEnd = roomColEnd[r];

    if (cStart >= 0 && cEnd >= cStart)
    {
     if (cEnd >= len)
     {
      cEnd = len - 1;
     }

     int col;

     for (col = cStart; col <= cEnd; col++)
     {
      char ch;
      ch = line[col];

      if (isKnownEntitySymbol(ch))
      {
       addRoomEntitySafe(roomEntities, entityCounts, activeFloorIdx, r, ch);

       if (activeFloorIdx == 0 && r == 3 && ch == ENT_ENERGY_PACK)
       {
        addRoomEntitySafe(roomEntities, entityCounts, activeFloorIdx, r, ch);
       }
      }
     }
    }
   }

   activeFloorIdx = -1;
  }
 }

 inFile.close();

 for (f = 0; f < NUM_FLOORS; f++)
 {
  if (!floorHeaderLoaded[f])
  {
   return false;
  }
 }

 return true;
}

int textToInt(const char* val)
{
 int number = 0;
 int i = 0;
 int sign = 1;

 if (val[i] == '-')
 {
  sign = -1;
  i++;
 }
 else if (val[i] == '+')
 {
  i++;
 }

 while (val[i] >= '0' && val[i] <= '9')
 {
  number = number * 10 + sign * (val[i] - '0');
  if (number > 520)
{
    return 520;
}

if (number < -520)
{
    return -520;
}
  i++;
 }

 return number;
}

bool loadInitialState(const char* filename,
                      int& playerFloor, int& playerRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft)
{
 if (filename == nullptr)
 {
  return false;
 }

 ifstream inFile(filename);

 if (!inFile.is_open())
 {
  return false;
 }

 playerFloor = 1;
 playerRoom = 1;
 energy = INITIAL_ENERGY;
 time = INITIAL_TIME;
 score = INITIAL_SCORE;
 inventoryCount = 0;
 emergencyTripsLeft = 0;

 int i;

 for (i = 0; i < MAX_INVENTORY_CAPACITY; i++)
 {
  inventory[i] = ENT_NONE;
 }

 for (i = 0; i < NUM_OBJECTIVES; i++)
 {
  objectives[i] = false;
 }

 char line[MAX_LINE_LEN];

 while (inFile.getline(line, MAX_LINE_LEN))
 {
  trimWhitespace(line);

  if (line[0] == '\0' || line[0] == '#')
  {
   continue;
  }

  char* colon;
  colon = strchr(line, ':');

  if (colon == nullptr)
  {
   continue;
  }

  *colon = '\0';

  char* key;
  char* val;

  key = line;
  val = colon + 1;

  trimWhitespace(key);
  trimWhitespace(val);

  if (stringEquals(key, "INITIAL_ENERGY"))
  {
   energy = clampInt(textToInt(val), 0, MAX_ENERGY);
  }
  else if (stringEquals(key, "INITIAL_TIME"))
  {
   time = clampInt(textToInt(val), 0, MAX_TIME);
  }
  else if (stringEquals(key, "INITIAL_SCORE"))
  {
   score = textToInt(val);

   if (score < 0)
   {
    score = 0;
   }
  }
  else if (stringEquals(key, "START_ROOM"))
  {
   if (strlen(val) >= 5 && val[0] == 'F' && val[2] == '-' && val[3] == 'R')
   {
    int f;
    int r;

    f = val[1] - '0';
    r = val[4] - '0';

    if (f >= 1 && f <= NUM_FLOORS && r >= 1 && r <= ROOMS_PER_FLOOR)
    {
     playerFloor = f;
     playerRoom = r;
    }
   }
  }
  else if (stringEquals(key, "PASSENGER_RESCUED"))
  {
   objectives[OBJ_PASSENGER_RESCUED] = stringEquals(val, "YES");
  }
  else if (stringEquals(key, "CAT_RESCUED"))
  {
   objectives[OBJ_CAT_SECURED] = stringEquals(val, "YES");
  }
  else if (stringEquals(key, "CABINET_UNLOCKED"))
  {
   objectives[OBJ_CABINET_UNLOCKED] = stringEquals(val, "YES");
  }
  else if (stringEquals(key, "TRAIN_KEY_COLLECTED"))
  {
   objectives[OBJ_TRAIN_KEY] = stringEquals(val, "YES");
  }
  else if (stringEquals(key, "FUSE_INSTALLED"))
  {
   objectives[OBJ_FUSE_INSTALLED] = stringEquals(val, "YES");
   objectives[OBJ_LIFT2_ACTIVE] = objectives[OBJ_FUSE_INSTALLED];
  }
  else if (stringEquals(key, "LIFT_PASS_COLLECTED"))
  {
   objectives[OBJ_LIFT_PASS] = stringEquals(val, "YES");
  }
  else if (stringEquals(key, "TRAIN_PREPARED"))
  {
   objectives[OBJ_TRAIN_PREPARED] = stringEquals(val, "YES");
  }
  else if (stringEquals(key, "PLAYER_AT_TRAIN"))
  {
   objectives[OBJ_MISSION_WON] = stringEquals(val, "YES");
  }
 }

 inFile.close();
 return true;
}

bool validateStartingRoom(int startFloor, int startRoom,
                          const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1])
{
 if (startFloor < 1 || startFloor > NUM_FLOORS)
 {
  return false;
 }

 if (startRoom < 1 || startRoom > ROOMS_PER_FLOOR)
 {
  return false;
 }
 
 if ((startFloor == 3 && startRoom >= 2) ||
    (startFloor == 4 && startRoom >= 3))
{
    return false;
}

 int fIdx;
 int rIdx;

 fIdx = startFloor - 1;
 rIdx = startRoom - 1;

 if (rIdx > 0 && horizontalConn[fIdx][rIdx - 1] != CONN_NONE &&
     horizontalConn[fIdx][rIdx - 1] != CONN_SOLID_WALL)
 {
  return true;
 }

 if (rIdx < ROOMS_PER_FLOOR - 1 && horizontalConn[fIdx][rIdx] != CONN_NONE &&
     horizontalConn[fIdx][rIdx] != CONN_SOLID_WALL)
 {
  return true;
 }

 if (startRoom == 1)
 {
  return true;
 }

 if ((startFloor == 1 || startFloor == 2) && (startRoom == 2 || startRoom == 3))
 {
  return true;
 }

 if ((startFloor == 2 || startFloor == 4 || startFloor == 5) && startRoom == 4)
 {
  return true;
 }

 return false;
}

const char* getEntityName(char entitySymbol)
{
 switch (entitySymbol)
 {
  case ENT_MASTER_KEY:
   return "Master Key";

  case ENT_ENERGY_PACK:
   return "Energy Pack";

  case ENT_EMERGENCY_TOOLKIT:
   return "Emergency Toolkit";

  case ENT_CLUE_4:
   return "Clue Digit 4";

  case ENT_FUSE:
   return "Fuse";

  case ENT_CAT:
   return "Stranded Cat";

  case ENT_CONTROL_PANEL:
   return "Control Panel";

  case ENT_LIFT_PASS:
   return "Lift Pass";

  case ENT_PASSENGER:
   return "Injured Passenger";

  case ENT_MEDICAL_KIT:
   return "Medical Kit";

  case ENT_EMERGENCY_CARD:
   return "Emergency Access Card";

  case ENT_CLUE_2:
   return "Clue Digit 2";

  case ENT_CLUE_7:
   return "Clue Digit 7";

  case ENT_CABINET_TRAIN_KEY:
   return "Security Cabinet / Train Key";

  case ENT_CAT_CARRIER:
   return "Cat Carrier";

  case ENT_OBSERVATION_TOKEN:
   return "Observation Token";

  default:
   return "Unknown Entity";
 }
}
