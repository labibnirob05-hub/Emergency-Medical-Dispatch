<<<<<<< HEAD
// hospital.h - hospital rooms, blood bank and indoor map
=======
// ============================================================================
//  Hospital.h  -  Hospital with rooms/beds, blood bank and an indoor map
//
//  * rooms : HashTable<Room>        key = room number            (custom)
//  * blood : HashTable<BloodRecord> key = blood group name       (custom)
//  * indoor: Graph  main gate -> lobby -> lift -> floor corridor -> room (custom)
//
//  Complexity (r = rooms in this hospital, V_in = indoor vertices)
//  -------------------------------------------------------------------------
//  addRoom()        O(1) average                   findFreeBed()    O(r)
//  setBlood()       O(1) average                   reserveBlood()   O(1) (<= 8 groups)
//  indoorRoute()    O((V_in+E_in) log V_in)        displayInventory() O(r^2) insertion
//                                                   sort of r rooms (r is small)
// ============================================================================
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
#ifndef HOSPITAL_H
#define HOSPITAL_H

#include "HashTable.h"
#include "Graph.h"

<<<<<<< HEAD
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
=======
// ------------------------------------------------------------ Room / bed record
struct Room {
    int         roomNumber;
    std::string department;
    int         bedType;
    int         totalBeds;
    int         freeBeds;
    int         indoorNode;      // vertex of this room in the hospital's indoor graph

    Room() : roomNumber(0), bedType(BED_GENERAL_O2), totalBeds(0), freeBeds(0), indoorNode(-1) {}

    // Used by HashTable::updateAvailability.  Refuses underflow and overflow.
    bool adjust(int delta) {
        int n = freeBeds + delta;
        if (n < 0 || n > totalBeds) return false;
        freeBeds = n;
        return true;
    }
    void print() const {
        std::cout << "Room " << roomNumber << "  " << std::left << std::setw(17) << department
                  << std::setw(18) << bedTypeName(bedType) << std::right
                  << " beds free: " << freeBeds << "/" << totalBeds
                  << (freeBeds == 0 ? "   [FULL]" : "") << "\n";
    }
};

// --------------------------------------------------------- Blood bank record
struct BloodRecord {
    int group;
    int units;
    BloodRecord() : group(0), units(0) {}
    bool adjust(int delta) {
        int n = units + delta;
        if (n < 0) return false;          // cannot go below zero (out of stock)
        units = n;
        return true;
    }
    void print() const { std::cout << std::left << std::setw(4) << bloodName(group) << std::right << units << " units\n"; }
};

// ------------------------------------------------------------------ Hospital
class Hospital {
public:
    std::string       id;            // e.g. "H1"
    std::string       name;
    int               cityGateNode;  // vertex of the main gate in the CITY graph
    int               index;         // position in the system's hospital array
    HashTable<Room>        rooms;
    HashTable<BloodRecord> blood;
    Graph             indoor;        // indoor floor-plan graph (vertex 0 = Main Gate)

private:
    int floorCorridor[10];           // indoor vertex of each floor's corridor (-1 = none)
    int lobbyNode, liftNode;
    Hospital(const Hospital&); Hospital& operator=(const Hospital&);

    int ensureFloor(int f) {
        if (floorCorridor[f] < 0) {
            int c = indoor.addVertex("Floor " + std::to_string(f) + " Corridor", NT_CORRIDOR);
            if (f == 1) indoor.addEdge(lobbyNode, c, 25);
            else        indoor.addEdge(liftNode, c, 12 * (f - 1) + 8);   // lift ride grows with floor
            floorCorridor[f] = c;
        }
        return floorCorridor[f];
    }

public:
    Hospital(const std::string& id_, const std::string& name_, int gateNode)
        : id(id_), name(name_), cityGateNode(gateNode), index(-1), rooms(16), blood(16) {
        for (int i = 0; i < 10; i++) floorCorridor[i] = -1;
        int gate = indoor.addVertex("Main Gate", NT_GATE);           // vertex 0
        lobbyNode = indoor.addVertex("Reception Lobby", NT_LOBBY);
        liftNode  = indoor.addVertex("Lift / Stairs", NT_LIFT);
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
        indoor.addEdge(gate, lobbyNode, 15);
        indoor.addEdge(lobbyNode, liftNode, 20);
    }

<<<<<<< HEAD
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
=======
    // ---- addRoom: floor is the first digit of the room number (302 -> floor 3).
    bool addRoom(int roomNumber, const std::string& dept, int bedType, int totalBeds, int freeBeds) {
        if (roomNumber < 100 || roomNumber > 999) {
            std::cout << "  [Hospital] ERROR: room number must be 100..999.\n"; return false;
        }
        if (totalBeds <= 0 || freeBeds < 0 || freeBeds > totalBeds) {
            std::cout << "  [Hospital] ERROR: invalid bed counts for room " << roomNumber << ".\n"; return false;
        }
        if (rooms.searchResource(std::to_string(roomNumber)) != nullptr) {
            std::cout << "  [Hospital] DUPLICATE: room " << roomNumber << " already exists.\n"; return false;
        }
        int floor = roomNumber / 100;
        int corridor = ensureFloor(floor);
        int rv = indoor.addVertex("Room " + std::to_string(roomNumber), NT_ROOM);
        indoor.addEdge(corridor, rv, 8 + (roomNumber % 100) % 15 * 3);   // walking distance (m)
        Room r;
        r.roomNumber = roomNumber; r.department = dept; r.bedType = bedType;
        r.totalBeds = totalBeds;   r.freeBeds = freeBeds; r.indoorNode = rv;
        return rooms.insertResource(std::to_string(roomNumber), r);
    }

    bool setBlood(int group, int units) {
        if (group < 0 || group >= BLOOD_GROUP_COUNT || units < 0) {
            std::cout << "  [Hospital] ERROR: invalid blood record.\n"; return false;
        }
        BloodRecord b; b.group = group; b.units = units;
        BloodRecord* ex = blood.searchResource(bloodName(group));
        if (ex) { *ex = b; return true; }
        return blood.insertResource(bloodName(group), b);
    }

    int bloodUnits(int group) const {
        BloodRecord* b = blood.searchResource(bloodName(group));
        return b ? b->units : 0;
    }

    // First compatible donor group (exact match first) that has stock; -1 if none.
    // Does NOT modify stock.  O(1) (at most 8 lookups).
    int findCompatibleBlood(int recipient) const {
        int donors[BLOOD_GROUP_COUNT];
        int n = bloodDonors(recipient, donors);
        for (int i = 0; i < n; i++) if (bloodUnits(donors[i]) > 0) return donors[i];
        return -1;
    }

    // Reserve one unit for the recipient.  Returns donor group or -1 (out of stock).
    int reserveBlood(int recipient) {
        int donor = findCompatibleBlood(recipient);
        if (donor == -1) return -1;
        blood.updateAvailability(bloodName(donor), -1);
        return donor;
    }
    void releaseBlood(int donor) { blood.updateAvailability(bloodName(donor), +1); }

    // ---- Find a free bed of the requested type.
    // Prefers a room of the requested department; otherwise any room with that
    // bed type.  Lowest room number wins (deterministic).   O(r)
    struct FindCtx { int bedType; const std::string* dept; Room* bestDept; Room* bestAny; };
    static void findCb(const std::string&, Room& r, void* c) {
        FindCtx* x = (FindCtx*)c;
        if (r.bedType != x->bedType || r.freeBeds <= 0) return;
        if (r.department == *x->dept && (!x->bestDept || r.roomNumber < x->bestDept->roomNumber)) x->bestDept = &r;
        if (!x->bestAny || r.roomNumber < x->bestAny->roomNumber) x->bestAny = &r;
    }
    Room* findFreeBed(int bedType, const std::string& dept, bool& deptMatched) const {
        FindCtx ctx = { bedType, &dept, nullptr, nullptr };
        rooms.forEach(findCb, &ctx);
        deptMatched = (ctx.bestDept != nullptr);
        return ctx.bestDept ? ctx.bestDept : ctx.bestAny;
    }

    // ---- Set every room of a bed type to "full" (used for stress tests).
    static void drainCb(const std::string&, Room& r, void* c) {
        if (r.bedType == *(int*)c) r.adjust(-r.freeBeds);
    }
    void drainBeds(int bedType) { rooms.forEach(drainCb, &bedType); }

    // ---- Indoor shortest path: main gate -> room.
    bool indoorRoute(int roomNumber, PathResult& out) const {
        Room* r = rooms.searchResource(std::to_string(roomNumber));
        if (!r) { std::cout << "  [Hospital] NOT FOUND: room " << roomNumber << ".\n"; return false; }
        return indoor.dijkstraShortestPath(0, r->indoorNode, out);
    }

    // ---- Display all rooms (sorted by room number) and the blood bank.
    struct ListCtx { Room** arr; int n; };
    static void listCb(const std::string&, Room& r, void* c) { ListCtx* x = (ListCtx*)c; x->arr[x->n++] = &r; }

    void displayInventory() const {
        std::cout << "\n  " << id << " - " << name << "   (city gate node " << cityGateNode << ")\n";
        printLine('-', 74);
        int n = rooms.size();
        if (n == 0) { std::cout << "  (no rooms registered)\n"; }
        else {
            Room** arr = new Room*[n];
            ListCtx ctx = { arr, 0 };
            rooms.forEach(listCb, &ctx);
            for (int i = 1; i < ctx.n; i++) {              // insertion sort by room number
                Room* key = arr[i]; int j = i - 1;
                while (j >= 0 && arr[j]->roomNumber > key->roomNumber) { arr[j + 1] = arr[j]; j--; }
                arr[j + 1] = key;
            }
            for (int i = 0; i < ctx.n; i++) { std::cout << "  "; arr[i]->print(); }
            delete[] arr;
        }
        std::cout << "  Blood bank: ";
        for (int g = 0; g < BLOOD_GROUP_COUNT; g++)
            std::cout << bloodName(g) << "=" << bloodUnits(g) << (g < BLOOD_GROUP_COUNT - 1 ? "  " : "\n");
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
    }
};

#endif
