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
#ifndef HOSPITAL_H
#define HOSPITAL_H

#include "HashTable.h"
#include "Graph.h"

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
        indoor.addEdge(gate, lobbyNode, 15);
        indoor.addEdge(lobbyNode, liftNode, 20);
    }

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
    }
};

#endif
