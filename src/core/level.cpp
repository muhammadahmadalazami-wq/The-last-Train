#include "level.h"
#include "physics.h"
#include "util.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
using namespace std;

bool isRoomLabelAt(const char* line, int index)
{
    return line[index] == 'F' && line[index + 1] >= '1' && line[index + 1] <= '9' && line[index + 2] == '-' && line[index + 3] == 'R' && line[index + 4] >= '1' && line[index + 4] <= '9';
}

const char* getEntityName(char entitySymbol)
{
    if (entitySymbol == ENT_MASTER_KEY)
    {
        return "Master Key";
    }
    else if (entitySymbol == ENT_ENERGY_PACK)
    {
        return "Energy Pack";
    }
    else if (entitySymbol == ENT_EMERGENCY_TOOLKIT)
    {
        return "Emergency Toolkit";
    }
    else if (entitySymbol == ENT_CLUE_4)
    {
        return "Clue Digit 4";
    }
    else if (entitySymbol == ENT_FUSE)
    {
        return "Fuse";
    }
    else if (entitySymbol == ENT_CAT)
    {
        return "Cat";
    }
    else if (entitySymbol == ENT_CONTROL_PANEL)
    {
        return "Control Panel";
    }
    else if (entitySymbol == ENT_LIFT_PASS)
    {
        return "Lift Pass";
    }
    else if (entitySymbol == ENT_PASSENGER)
    {
        return "Injured Passenger";
    }
    else if (entitySymbol == ENT_MEDICAL_KIT)
    {
        return "Medical Kit";
    }
    else if (entitySymbol == ENT_EMERGENCY_CARD)
    {
        return "Emergency Access Card";
    }
    else if (entitySymbol == ENT_CLUE_2)
    {
        return "Clue Digit 2";
    }
    else if (entitySymbol == ENT_CLUE_7)
    {
        return "Clue Digit 7";
    }
    else if (entitySymbol == ENT_CABINET_TRAIN_KEY)
    {
        return "Cabinet / Train Key";
    }
    else if (entitySymbol == ENT_CAT_CARRIER)
    {
        return "Cat Carrier";
    }
    else if (entitySymbol == ENT_OBSERVATION_TOKEN)
    {
        return "Observation Token";
    }

    return "Unknown";
}

const char* getRoomName(int floor, int room)
{
    const char* names[NUM_FLOORS][ROOMS_PER_FLOOR] =
    {
        {"Entrance Lobby", "Reception", "Waiting Area", "Utility Room"},
        {"Lounge", "Archive", "Lab", "Meeting Room"},
        {"Stairwell Annex", "Security Vestibule", "Animal Room", "Control Room"},
        {"First Aid Station", "Medical Room", "Maintenance Corridor", "Office"},
        {"Security Room", "Train Boarding Platform", "Storage Room", "Observation Deck"}
    };

    if (floor < 1 || floor > NUM_FLOORS || room < 1 || room > ROOMS_PER_FLOOR)
    {
        return "Unknown Room";
    }

    return names[floor - 1][room - 1];
}

const char* getConnectionName(char connType)
{
    if (connType == CONN_DOOR)
    {
        return "Door";
    }
    else if (connType == CONN_WINDOW)
    {
        return "Window";
    }
    else if (connType == CONN_LOCKED_DOOR)
    {
        return "Locked Door";
    }
    else if (connType == CONN_SOLID_WALL)
    {
        return "Solid Wall";
    }
    else if (connType == CONN_STAIRS)
    {
        return "Stairs";
    }
    else if (connType == CONN_LIFT1)
    {
        return "Lift 1";
    }
    else if (connType == CONN_LIFT2)
    {
        return "Lift 2";
    }

    return "None";
}

bool loadBuildingMap(const char* filename,
                     char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1],
                     char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                     int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    for (int f = 0; f < NUM_FLOORS; f++)
    {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            entityCounts[f][r] = 0;

            for (int e = 0; e < MAX_ENTITIES_PER_ROOM; e++)
            {
                roomEntities[f][r][e] = ENT_NONE;
            }

            if (r < ROOMS_PER_FLOOR - 1)
            {
                horizontalConn[f][r] = CONN_NONE;
            }
        }
    }

    ifstream file(filename);

    if (!file)
    {
        cout << "Error: could not open map file " << filename << endl;
        return false;
    }

    char* line = new char[MAX_LINE_LEN];
    char* itemLine = new char[MAX_LINE_LEN];

    bool floorSeen[NUM_FLOORS];

    for (int f = 0; f < NUM_FLOORS; f++)
    {
        floorSeen[f] = false;
    }

    bool ok = true;
    int roomsFound = 0;

    while (ok && file.getline(line, MAX_LINE_LEN))
    {
        if (isBlankLine(line))
        {
            break;
        }

        int labelCol[ROOMS_PER_FLOOR];
        int found = 0;
        int floor = 0;

        for (int i = 0; line[i] != '\0'; i++)
        {
            if (isRoomLabelAt(line, i))
            {
                int f = line[i + 1] - '0';
                int r = line[i + 4] - '0';

                if (found >= ROOMS_PER_FLOOR || r != found + 1 ||
                    (found > 0 && f != floor) || f < 1 || f > NUM_FLOORS)
                {
                    cout << "Error: room labels are not in order on map line: " << line << endl;
                    ok = false;
                    break;
                }

                labelCol[found] = i;
                floor = f;
                found++;
                i = i + 4;
            }
        }

        if (!ok || found == 0)
        {
            continue;
        }

        if (found != ROOMS_PER_FLOOR || floorSeen[floor - 1])
        {
            cout << "Error: floor " << floor << " is not drawn correctly in the map." << endl;
            ok = false;
            continue;
        }

        floorSeen[floor - 1] = true;
        roomsFound = roomsFound + found;

        for (int r = 0; r < ROOMS_PER_FLOOR - 1; r++)
        {
            char conn = CONN_NONE;

            for (int c = labelCol[r] + 5; c < labelCol[r + 1]; c++)
            {
                if (line[c] != ' ')
                {
                    if (line[c] == 'L' && line[c + 1] == '1')
                    {
                        conn = CONN_LIFT1;
                    }
                    else
                    {
                        conn = line[c];
                    }
                    break;
                }
            }

            if (conn == CONN_DOOR || conn == CONN_WINDOW ||
                conn == CONN_LOCKED_DOOR || conn == CONN_SOLID_WALL ||
                conn == CONN_LIFT1)
            {
                horizontalConn[floor - 1][r] = conn;
            }
            else
            {
                cout << "Error: unknown connection between F" << floor << "-R" << r + 1
                     << " and F" << floor << "-R" << r + 2 << endl;
                ok = false;
            }
        }

        if (!file.getline(itemLine, MAX_LINE_LEN))
        {
            cout << "Error: item line missing under floor " << floor << endl;
            ok = false;
            continue;
        }

        int lineLength = 0;

        while (itemLine[lineLength] != '\0')
        {
            lineLength++;
        }

        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            int startCol = labelCol[r] - 1;
            int endCol = labelCol[r] + 11;

            if (r < ROOMS_PER_FLOOR - 1)
            {
                endCol = labelCol[r + 1] - 1;
            }

            for (int c = startCol; c < endCol && c < lineLength; c++)
            {
                char symbol = itemLine[c];

                if (symbol == ' ' || symbol == '|')
                {
                    continue;
                }

                if (stringEquals(getEntityName(symbol), "Unknown"))
                {
                    continue;
                }

                if (entityCounts[floor - 1][r] >= MAX_ENTITIES_PER_ROOM)
                {
                    cout << "Error: too many items in F" << floor << "-R" << r + 1 << endl;
                    ok = false;
                    break;
                }

                roomEntities[floor - 1][r][entityCounts[floor - 1][r]] = symbol;
                entityCounts[floor - 1][r]++;
            }
        }
    }

    delete[] line;
    delete[] itemLine;
    line = nullptr;
    itemLine = nullptr;

    file.close();

    if (!ok)
    {
        return false;
    }

    if (roomsFound != TOTAL_ROOMS)
    {
        cout << "Error: map has " << roomsFound << " rooms, expected " << TOTAL_ROOMS << endl;
        return false;
    }

    return true;
}

bool loadInitialState(const char* filename,
                      int& playerFloor, int& playerRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft)
{
    playerFloor = 0;
    playerRoom = 0;
    energy = INITIAL_ENERGY;
    time = INITIAL_TIME;
    score = INITIAL_SCORE;
    inventoryCount = 0;

    for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++)
    {
        inventory[i] = ENT_NONE;
    }

    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        objectives[i] = false;
    }

    emergencyTripsLeft = 0;

    ifstream file(filename);

    if (!file)
    {
        cout << "Error: could not open " << filename << endl;
        return false;
    }

    char line[MAX_LINE_LEN];
    char key[MAX_NAME_LEN];
    char value[MAX_LINE_LEN];

    while (file.getline(line, MAX_LINE_LEN))
    {
        if (!splitKeyValue(line, key, MAX_NAME_LEN, value, MAX_LINE_LEN))
        {
            continue;
        }

        bool yes = stringEquals(value, "YES");

        if (stringEquals(key, "START_ROOM"))
        {
            int f = 0;
            int r = 0;

            if (parseRoomLabel(value, f, r))
            {
                playerFloor = f;
                playerRoom = r;
            }
        }
        else if (stringEquals(key, "INITIAL_ENERGY"))
        {
            energy = clampInt(atoi(value), 0, MAX_ENERGY);
        }
        else if (stringEquals(key, "INITIAL_TIME"))
        {
            time = clampInt(atoi(value), 0, MAX_TIME);
        }
        else if (stringEquals(key, "INITIAL_SCORE"))
        {
            score = clampInt(atoi(value), 0, MAX_POSSIBLE_SCORE);
        }
        else if (stringEquals(key, "INITIAL_INVENTORY"))
        {
            if (!stringEquals(value, "NONE"))
            {
                for (int i = 0; value[i] != '\0'; i++)
                {
                    if (value[i] != ' ' && !stringEquals(getEntityName(value[i]), "Unknown"))
                    {
                        addItem(inventory, inventoryCount, value[i]);
                    }
                }
            }
        }
        else if (stringEquals(key, "CLUES_COLLECTED"))
        {
            for (int i = 0; value[i] != '\0'; i++)
            {
                if (value[i] == ENT_CLUE_4)
                {
                    objectives[OBJ_CLUE_4] = true;
                }
                else if (value[i] == ENT_CLUE_2)
                {
                    objectives[OBJ_CLUE_2] = true;
                }
                else if (value[i] == ENT_CLUE_7)
                {
                    objectives[OBJ_CLUE_7] = true;
                }
            }
        }
        else if (stringEquals(key, "PASSENGER_RESCUED"))
        {
            objectives[OBJ_PASSENGER_RESCUED] = yes;
        }
        else if (stringEquals(key, "CAT_RESCUED"))
        {
            objectives[OBJ_CAT_SECURED] = yes;
        }
        else if (stringEquals(key, "CABINET_UNLOCKED"))
        {
            objectives[OBJ_CABINET_UNLOCKED] = yes;
        }
        else if (stringEquals(key, "TRAIN_KEY_COLLECTED"))
        {
            objectives[OBJ_TRAIN_KEY] = yes;
        }
        else if (stringEquals(key, "FUSE_INSTALLED"))
        {
            objectives[OBJ_FUSE_INSTALLED] = yes;
        }
        else if (stringEquals(key, "LIFT_PASS_COLLECTED"))
        {
            objectives[OBJ_LIFT_PASS] = yes;
        }
        else if (stringEquals(key, "TRAIN_PREPARED"))
        {
            objectives[OBJ_TRAIN_PREPARED] = yes;
        }
    }

    file.close();

    if (energy <= 0 || time <= 0)
    {
        cout << "Error: starting Energy and Time must be more than 0." << endl;
        return false;
    }

    return true;
}

bool validateStartingRoom(int startFloor, int startRoom,
                          const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1])
{
    if (startFloor < 1 || startFloor > NUM_FLOORS ||
        startRoom < 1 || startRoom > ROOMS_PER_FLOOR)
    {
        cout << "That room does not exist. Floors are 1-5 and rooms are 1-4." << endl;
        return false;
    }

    bool reached[NUM_FLOORS][ROOMS_PER_FLOOR];

    for (int f = 0; f < NUM_FLOORS; f++)
    {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            reached[f][r] = false;
        }
    }

    reached[startFloor - 1][startRoom - 1] = true;

    bool changed = true;

    while (changed)
    {
        changed = false;

        for (int f1 = 1; f1 <= NUM_FLOORS; f1++)
        {
            for (int r1 = 1; r1 <= ROOMS_PER_FLOOR; r1++)
            {
                if (!reached[f1 - 1][r1 - 1])
                {
                    continue;
                }

                for (int f2 = 1; f2 <= NUM_FLOORS; f2++)
                {
                    for (int r2 = 1; r2 <= ROOMS_PER_FLOOR; r2++)
                    {
                        char type = CONN_NONE;

                        if (!reached[f2 - 1][r2 - 1] &&
                            isDirectlyConnected(f1, r1, f2, r2, horizontalConn, type))
                        {
                            reached[f2 - 1][r2 - 1] = true;
                            changed = true;
                        }
                    }
                }
            }
        }
    }

    int count = 0;

    for (int f = 0; f < NUM_FLOORS; f++)
    {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            if (reached[f][r])
            {
                count++;
            }
        }
    }

    cout << "Reachability check: " << count << " of " << TOTAL_ROOMS
         << " rooms can be reached from F" << startFloor << "-R" << startRoom << "." << endl;

    if (!reached[4][1])
    {
        cout << "The Train Boarding Platform (F5-R2) cannot be reached from this room." << endl;
        return false;
    }

    return true;
}
