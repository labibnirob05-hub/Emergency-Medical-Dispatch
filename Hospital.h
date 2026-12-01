// hospital.h - hospital rooms, blood bank and indoor map
#ifndef HOSPITAL_H
#define HOSPITAL_H

#include "HashTable.h"
#include "Graph.h"

const int MAX_ROOMS = 30;

struct Room
{
    int roomNumber;
    char department[32];
    int bedType;
    int totalBeds;
    int freeBeds;
    int indoorNode;       // this room's vertex in the hospital's indoor graph
};

bool changeFreeBeds(Room &r, int delta)
{
    int n = r.freeBeds + delta;
    if (n < 0 || n > r.totalBeds)
        return false;
    r.freeBeds = n;
    return true;
}

void printRoom(Room &r)
{
    printf("Room %d  %-17s%-18s beds free: %d/%d%s\n",
           r.roomNumber, r.department, bedTypeName(r.bedType),
           r.freeBeds, r.totalBeds, (r.freeBeds == 0 ? "   [FULL]" : ""));
}

class Hospital
{
public:
    char id[16];            // for example "H1"
    char name[64];
    int cityGateNode;       // main gate vertex in the CITY graph
    int index;              // position in the system's hospital array

    Room rooms[MAX_ROOMS];
    int roomCount;
    HashTable roomIndex;    // room number (as text) -> position in rooms[]
    HashTable blood;        // blood group name -> units in stock
    Graph indoor;           // indoor floor plan (vertex 0 = Main Gate)

private:
    int floorCorridor[10];  // corridor vertex of each floor (-1 = not made yet)
    int lobbyNode;
    int liftNode;

    // makes the corridor of a floor the first time a room needs it
    int ensureFloor(int floorNo)
    {
        if (floorCorridor[floorNo] < 0)
        {
            char label[32];
            sprintf(label, "Floor %d Corridor", floorNo);
            int c = indoor.addVertex(label, NT_CORRIDOR);
            if (floorNo == 1)
                indoor.addEdge(lobbyNode, c, 25);
            else
                indoor.addEdge(liftNode, c, 12 * (floorNo - 1) + 8);
            floorCorridor[floorNo] = c;
        }
        return floorCorridor[floorNo];
    }

public:
    Hospital()
    {
        id[0] = '\0';
        name[0] = '\0';
        cityGateNode = -1;
        index = -1;
        roomCount = 0;
        lobbyNode = -1;
        liftNode = -1;
        for (int i = 0; i < 10; i++)
            floorCorridor[i] = -1;
    }

    // call this once after creating the hospital
    void setup(const char id_[], const char name_[], int gateNode)
    {
        copyStr(id, id_, 16);
        copyStr(name, name_, 64);
        cityGateNode = gateNode;

        int gate = indoor.addVertex("Main Gate", NT_GATE);
        lobbyNode = indoor.addVertex("Reception Lobby", NT_LOBBY);
        liftNode = indoor.addVertex("Lift / Stairs", NT_LIFT);
        indoor.addEdge(gate, lobbyNode, 15);
        indoor.addEdge(lobbyNode, liftNode, 20);
    }

    // position of a room in rooms[], or -1 if there is no such room
    int findRoom(int roomNumber)
    {
        char key[16];
        sprintf(key, "%d", roomNumber);
        return roomIndex.searchKey(key);
    }

    bool addRoom(int roomNumber, const char dept[], int bedType, int totalBeds, int freeBeds)
    {
        if (roomNumber < 100 || roomNumber > 999)
        {
            printf("  [Hospital] ERROR: room number must be 100..999.\n");
            return false;
        }
        if (totalBeds <= 0 || freeBeds < 0 || freeBeds > totalBeds)
        {
            printf("  [Hospital] ERROR: invalid bed counts for room %d.\n", roomNumber);
            return false;
        }
        if (findRoom(roomNumber) != -1)
        {
            printf("  [Hospital] DUPLICATE: room %d already exists.\n", roomNumber);
            return false;
        }
        if (roomCount >= MAX_ROOMS)
        {
            printf("  [Hospital] ERROR: no space for more rooms (max %d).\n", MAX_ROOMS);
            return false;
        }

        // add the room to the indoor map
        int floorNo = roomNumber / 100;
        int corridor = ensureFloor(floorNo);
        char label[32];
        sprintf(label, "Room %d", roomNumber);
        int roomVertex = indoor.addVertex(label, NT_ROOM);
        indoor.addEdge(corridor, roomVertex, 8 + (roomNumber % 100) % 15 * 3);

        // store the room record
        Room &r = rooms[roomCount];
        r.roomNumber = roomNumber;
        copyStr(r.department, dept, 32);
        r.bedType = bedType;
        r.totalBeds = totalBeds;
        r.freeBeds = freeBeds;
        r.indoorNode = roomVertex;

        char key[16];
        sprintf(key, "%d", roomNumber);
        roomIndex.insertKey(key, roomCount);
        roomCount++;
        return true;
    }

    // change the free beds of a room by +/- delta
    bool changeBeds(int roomNumber, int delta)
    {
        int pos = findRoom(roomNumber);
        if (pos == -1)
        {
            printf("  [Hospital] NOT FOUND: room %d.\n", roomNumber);
            return false;
        }
        if (!changeFreeBeds(rooms[pos], delta))
        {
            printf("  [Hospital] REJECTED: free beds of room %d cannot change by %d.\n", roomNumber, delta);
            return false;
        }
        return true;
    }

    // department; if none, the lowest room number of any department
    int findFreeBed(int bedType, const char dept[], bool &deptMatched)
    {
        int bestDept = -1;
        int bestAny = -1;

        for (int i = 0; i < roomCount; i++)
        {
            if (rooms[i].bedType != bedType || rooms[i].freeBeds <= 0)
                continue;

            if (bestAny == -1 || rooms[i].roomNumber < rooms[bestAny].roomNumber)
                bestAny = i;

            if (strcmp(rooms[i].department, dept) == 0)
            {
                if (bestDept == -1 || rooms[i].roomNumber < rooms[bestDept].roomNumber)
                    bestDept = i;
            }
        }

        deptMatched = (bestDept != -1);
        if (bestDept != -1)
            return bestDept;
        return bestAny;
    }

    // test helper: make every bed of a type FULL
    void drainBeds(int bedType)
    {
        for (int i = 0; i < roomCount; i++)
            if (rooms[i].bedType == bedType)
                rooms[i].freeBeds = 0;
    }

    bool setBlood(int group, int units)
    {
        if (group < 0 || group >= BLOOD_GROUP_COUNT || units < 0)
        {
            printf("  [Hospital] ERROR: invalid blood record.\n");
            return false;
        }
        if (blood.searchKey(bloodName(group)) != -1)
            return blood.updateValue(bloodName(group), units);
        return blood.insertKey(bloodName(group), units);
    }

    int bloodUnits(int group)
    {
        int units = blood.searchKey(bloodName(group));
        if (units < 0)
            return 0;
        return units;
    }

    // change stock by +/- delta. Fails if stock would go below 0
    bool changeBlood(int group, int delta)
    {
        int units = blood.searchKey(bloodName(group));
        if (units < 0)
        {
            printf("  [Hospital] NOT FOUND: blood group %s.\n", bloodName(group));
            return false;
        }
        if (units + delta < 0)
        {
            printf("  [Hospital] REJECTED: blood stock cannot go below 0.\n");
            return false;
        }
        return blood.updateValue(bloodName(group), units + delta);
    }

    // first compatible donor group that is in stock (-1 if none)
    int findCompatibleBlood(int recipient)
    {
        int donors[BLOOD_GROUP_COUNT];
        int n = bloodDonors(recipient, donors);
        for (int i = 0; i < n; i++)
            if (bloodUnits(donors[i]) > 0)
                return donors[i];
        return -1;
    }

    int reserveBlood(int recipient)
    {
        int donor = findCompatibleBlood(recipient);
        if (donor == -1)
            return -1;
        changeBlood(donor, -1);
        return donor;
    }

    void releaseBlood(int donor)
    {
        changeBlood(donor, +1);
    }

    bool indoorRoute(int roomNumber, PathResult &out)
    {
        int pos = findRoom(roomNumber);
        if (pos == -1)
        {
            printf("  [Hospital] NOT FOUND: room %d.\n", roomNumber);
            return false;
        }
        return indoor.dijkstraShortestPath(0, rooms[pos].indoorNode, out);
    }

    void displayInventory()
    {
        printf("\n  %s - %s   (city gate node %d)\n", id, name, cityGateNode);
        printLine('-', 74);

        if (roomCount == 0)
            printf("  (no rooms registered)\n");
        else
        {
            // sort room positions by room number (insertion sort)
            int order[MAX_ROOMS];
            for (int i = 0; i < roomCount; i++)
                order[i] = i;
            for (int i = 1; i < roomCount; i++)
            {
                int key = order[i];
                int j = i - 1;
                while (j >= 0 && rooms[order[j]].roomNumber > rooms[key].roomNumber)
                {
                    order[j + 1] = order[j];
                    j--;
                }
                order[j + 1] = key;
            }
            for (int i = 0; i < roomCount; i++)
            {
                printf("  ");
                printRoom(rooms[order[i]]);
            }
        }

        printf("  Blood bank: ");
        for (int g = 0; g < BLOOD_GROUP_COUNT; g++)
        {
            printf("%s=%d", bloodName(g), bloodUnits(g));
            if (g < BLOOD_GROUP_COUNT - 1)
                printf("  ");
            else
                printf("\n");
        }
    }
};

#endif
