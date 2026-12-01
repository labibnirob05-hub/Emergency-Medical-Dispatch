<<<<<<< HEAD
// emergencySystem.h - joins heap, graph and hash table together
=======
// ============================================================================
//  EmergencySystem.h  -  Orchestrates the three custom data structures
//
//    MaxHeap    -> who is served first          (triage queue)
//    Graph      -> where to go / how to get there (Dijkstra, outdoor + indoor)
//    HashTable  -> what resources exist         (symptom rules, hospital
//                                                index, rooms/beds, blood bank)
// ============================================================================
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
#ifndef EMERGENCYSYSTEM_H
#define EMERGENCYSYSTEM_H

#include "Patient.h"
#include "Ambulance.h"
#include "MaxHeap.h"
#include "Graph.h"
#include "HashTable.h"
#include "Hospital.h"

<<<<<<< HEAD
const int MAX_HOSPITALS = 5;
const int MAX_AMBULANCES = 10;
const int MAX_RULES = 40;

// one symptom rule:  keyword -> department + bed type
struct SymptomRule
{
    char keyword[32];
    char department[32];
    int bedType;
    int priority;
};

void setError(char err[], const char message[])
{
    if (err != NULL)
        strcpy(err, message);
}

class EmergencySystem
{
public:
    Graph city;
    Hospital hospitals[MAX_HOSPITALS];
    int hospCount;
    Ambulance fleet[MAX_AMBULANCES];
    int fleetCount;
    SymptomRule rules[MAX_RULES];
    int ruleCount;

    int lastPatientId;
    char lastPatientName[50];
    char lastAmbulanceName[30];
    PathResult lastRoute1;      // ambulance -> patient
    PathResult lastRoute2;      // patient -> hospital

private:
    HashTable hospitalIndex;    // hospital id text ("H1") -> position in hospitals[]
    HashTable symptomTable;     // keyword -> position in rules[]
    MaxHeap triage;
    int arrivalCounter;
    int nextPatientId;

    int newHospital(const char id[], const char name[], int gateNode)
    {
        if (hospCount >= MAX_HOSPITALS)
            return -1;
        hospitals[hospCount].setup(id, name, gateNode);
        hospitals[hospCount].index = hospCount;
        hospitalIndex.insertKey(id, hospCount);
        hospCount++;
        return hospCount - 1;
    }

    void addAmbulance(int id, const char name[], int station)
    {
        if (fleetCount >= MAX_AMBULANCES)
            return;
        initAmbulance(fleet[fleetCount], id, name, station);
        fleetCount++;
    }

    void addRule(const char keyword[], const char dept[], int bedType, int priority)
    {
        if (ruleCount >= MAX_RULES)
            return;
        copyStr(rules[ruleCount].keyword, keyword, 32);
        copyStr(rules[ruleCount].department, dept, 32);
        rules[ruleCount].bedType = bedType;
        rules[ruleCount].priority = priority;
        symptomTable.insertKey(keyword, ruleCount);
        ruleCount++;
    }

    void setBloodStock(int h, int stock[])
    {
        for (int g = 0; g < BLOOD_GROUP_COUNT; g++)
            hospitals[h].setBlood(g, stock[g]);
    }

    // returns how many hospitals are reachable
    int rankHospitals(int houseNode, int order[], int hd[], bool verbose)
    {
        int dist[MAX_VERTICES];
        int parent[MAX_VERTICES];
        int k = 0;

        city.dijkstraAll(houseNode, dist, parent);

        for (int h = 0; h < hospCount; h++)
        {
            int d = dist[hospitals[h].cityGateNode];
            if (d >= INF_DIST)
            {
                if (verbose)
                    printf("     - %s: UNREACHABLE from the patient's location (no road path).\n", hospitals[h].name);
                continue;
            }
            // insertion sort by distance
            int j = k - 1;
            while (j >= 0 && hd[j] > d)
            {
                order[j + 1] = order[j];
                hd[j + 1] = hd[j];
                j--;
            }
            order[j + 1] = h;
            hd[j + 1] = d;
            k++;
        }
        return k;
    }

    void reserveBloodFor(Patient &p, int h, int order[], int hd[], int k)
    {
        Hospital &H = hospitals[h];
        int donor = H.reserveBlood(p.bloodGroup);

        if (donor >= 0)
        {
            p.donorGroup = donor;
            printf("  [Blood ] %s: 1 unit of %s RESERVED for %s patient%s.\n",
                   H.name, bloodName(donor), bloodName(p.bloodGroup),
                   (donor != p.bloodGroup ? " (compatible substitute - exact group out of stock)" : ""));
            return;
        }

        printf("  [Blood ] *** OUT OF STOCK *** at %s for %s (no compatible units).\n",
               H.name, bloodName(p.bloodGroup));

        // look for another hospital that has compatible blood
        for (int i = 0; i < k; i++)
        {
            int other = order[i];
            if (other == h)
                continue;
            int d = hospitals[other].findCompatibleBlood(p.bloodGroup);
            if (d >= 0)
            {
                printf("          -> Request emergency transfer from %s (%d m away, %d units of %s in stock).\n",
                       hospitals[other].name, hd[i], hospitals[other].bloodUnits(d), bloodName(d));
                return;
            }
        }
        printf("          -> No hospital in reach has compatible blood. Escalate to central blood bank.\n");
    }

    bool bedPass(Patient &p, int bedType, int order[], int hd[], int k, bool fallback)
    {
        for (int i = 0; i < k; i++)
        {
            Hospital &H = hospitals[order[i]];
            bool deptMatch = false;
            int r = H.findFreeBed(bedType, p.department, deptMatch);

            printf("     %d. %-30s%5d m  -> ", i + 1, H.name, hd[i]);

            if (r == -1)
            {
                printf("no free %s bed\n", bedTypeName(bedType));
                continue;
            }

            // reserve the bed
            changeFreeBeds(H.rooms[r], -1);
            p.hospitalIdx = H.index;
            copyStr(p.hospitalName, H.name, 64);
            p.roomNumber = H.rooms[r].roomNumber;
            p.allocatedBed = bedType;

            printf("FREE: Room %d (%s, %s) -> RESERVED", H.rooms[r].roomNumber,
                   H.rooms[r].department, bedTypeName(bedType));
            if (!deptMatch)
                printf("  [dept differs from requested %s]", p.department);
            if (fallback)
                printf("  [stabilisation bed - requested bed type unavailable]");
            printf("\n");

            reserveBloodFor(p, order[i], order, hd, k);
=======
// ------------------------------------------------ symptom keyword -> department
struct SymptomRule {
    std::string keyword;
    std::string department;
    int         bedType;
    int         priority;      // when several keywords match, the highest priority wins
    SymptomRule() : bedType(BED_EMERGENCY), priority(0) {}
    void print() const {
        std::cout << std::left << std::setw(13) << keyword << " -> " << std::setw(17) << department
                  << std::setw(18) << bedTypeName(bedType) << std::right << " priority " << priority << "\n";
    }
};

class EmergencySystem {
private:
    Graph                  city;                // outdoor road network
    Hospital**             hospitals;           // dynamic array of owned pointers
    int                    hospCount, hospCap;
    HashTable<Hospital*>   hospitalIndex;       // id -> Hospital*
    Ambulance*             fleet;
    int                    fleetCount, fleetCap;
    MaxHeap                triage;
    HashTable<SymptomRule> symptomTable;
    long                   arrivalCounter;
    int                    nextPatientId;

    EmergencySystem(const EmergencySystem&); EmergencySystem& operator=(const EmergencySystem&);

    // ------------------------------------------------------------ small helpers
    void addHospital(Hospital* h) {
        if (hospCount == hospCap) {
            Hospital** b = new Hospital*[hospCap * 2];
            for (int i = 0; i < hospCount; i++) b[i] = hospitals[i];
            delete[] hospitals; hospitals = b; hospCap *= 2;
        }
        h->index = hospCount;
        hospitals[hospCount++] = h;
        hospitalIndex.insertResource(h->id, h);
    }
    void addAmbulance(const Ambulance& a) {
        if (fleetCount == fleetCap) {
            Ambulance* b = new Ambulance[fleetCap * 2];
            for (int i = 0; i < fleetCount; i++) b[i] = fleet[i];
            delete[] fleet; fleet = b; fleetCap *= 2;
        }
        fleet[fleetCount++] = a;
    }
    void addRule(const char* kw, const char* dept, int bed, int prio) {
        SymptomRule r; r.keyword = kw; r.department = dept; r.bedType = bed; r.priority = prio;
        symptomTable.insertResource(kw, r);
    }

    // Rank every REACHABLE hospital by road distance from a house (Dijkstra once,
    // then insertion sort).  order[] = hospital indices, hd[] = distances.
    // Time O((V+E) log V + H^2) with H hospitals.  Returns the number written.
    int rankHospitals(int houseNode, int* order, int* hd, bool verbose) const {
        int n = city.vertexCount();
        int* dist = new int[n]; int* par = new int[n];
        city.dijkstraAll(houseNode, dist, par);
        int k = 0;
        for (int h = 0; h < hospCount; h++) {
            int d = dist[hospitals[h]->cityGateNode];
            if (d >= INF_DIST) {
                if (verbose) std::cout << "     - " << hospitals[h]->name << ": UNREACHABLE from the patient's location (no road path).\n";
                continue;
            }
            int j = k - 1;                                   // insertion sort by distance
            while (j >= 0 && hd[j] > d) { order[j + 1] = order[j]; hd[j + 1] = hd[j]; j--; }
            order[j + 1] = h; hd[j + 1] = d; k++;
        }
        delete[] dist; delete[] par;
        return k;
    }

    // Try to reserve a bed of `bedType` in the ranked hospitals.
    bool bedPass(Patient& p, int bedType, const int* order, const int* hd, int k, bool fallback) {
        for (int i = 0; i < k; i++) {
            Hospital* H = hospitals[order[i]];
            bool deptMatch = false;
            Room* r = H->findFreeBed(bedType, p.department, deptMatch);
            std::cout << "     " << (i + 1) << ". " << std::left << std::setw(30) << H->name << std::right
                      << std::setw(5) << hd[i] << " m  -> ";
            if (!r) { std::cout << "no free " << bedTypeName(bedType) << " bed\n"; continue; }
            r->adjust(-1);                                           // reserve the bed
            p.hospitalIdx = H->index; p.hospitalName = H->name;
            p.roomNumber = r->roomNumber; p.allocatedBed = bedType;
            std::cout << "FREE: Room " << r->roomNumber << " (" << r->department << ", " << bedTypeName(bedType)
                      << ") -> RESERVED";
            if (!deptMatch) std::cout << "  [dept differs from requested " << p.department << "]";
            if (fallback)   std::cout << "  [stabilisation bed - requested bed type unavailable]";
            std::cout << "\n";
            reserveBloodFor(p, H, order, hd, k);
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
            return true;
        }
        return false;
    }

<<<<<<< HEAD
    // finds a hospital bed + blood for the patient
    bool allocateResources(Patient &p)
    {
        int order[MAX_HOSPITALS];
        int hd[MAX_HOSPITALS];
        bool ok = false;

        printf("  [Search] Hospitals ranked by road distance from the patient's house (Dijkstra):\n");
        int k = rankHospitals(p.houseNode, order, hd, true);

        if (k == 0)
        {
            printf("  [Search] *** NO HOSPITAL IS REACHABLE from \"%s\" ***\n", city.getName(p.houseNode));
            return false;
        }

        ok = bedPass(p, p.bedType, order, hd, k, false);

        if (!ok && p.bedType != BED_EMERGENCY)
        {
            printf("  [Search] No %s bed anywhere nearby. Trying an Emergency bed for stabilisation...\n",
                   bedTypeName(p.bedType));
            ok = bedPass(p, BED_EMERGENCY, order, hd, k, true);
        }
        if (!ok)
            printf("  [Search] *** NO SUITABLE BED AVAILABLE IN ANY NEARBY HOSPITAL *** (patient is waitlisted)\n");
        return ok;
    }

    // gives the patient's bed and blood back
    void releaseResources(Patient &p)
    {
        if (p.hospitalIdx >= 0)
        {
            Hospital &H = hospitals[p.hospitalIdx];
            H.changeBeds(p.roomNumber, +1);
            if (p.donorGroup >= 0)
                H.releaseBlood(p.donorGroup);
        }
    }

    bool classifySymptoms(const char text[], char dept[], int &bedType, char keywordOut[])
    {
        char low[200];
        int bestPriority = -1;
        int i = 0;

        toLowerCopy(low, text, 200);

        while (low[i] != '\0')
        {
            if (!isalpha((unsigned char)low[i]))
            {
                i++;
                continue;
            }

            // cut one word out of the text
            char word[32];
            int len = 0;
            while (low[i] != '\0' && isalpha((unsigned char)low[i]))
            {
                if (len < 31)
                {
                    word[len] = low[i];
                    len++;
                }
                i++;
            }
            word[len] = '\0';

            int pos = symptomTable.searchKey(word);
            if (pos != -1 && rules[pos].priority > bestPriority)
            {
                bestPriority = rules[pos].priority;
                copyStr(dept, rules[pos].department, 32);
                bedType = rules[pos].bedType;
                copyStr(keywordOut, rules[pos].keyword, 32);
            }
        }

        if (bestPriority < 0)
        {
            copyStr(dept, "Trauma", 32);
            bedType = BED_EMERGENCY;
            copyStr(keywordOut, "(none)", 32);
            return false;
        }
        return true;
    }

    void setSummary(char summary[], int summarySize, const char text[])
    {
        if (summary != NULL && summarySize > 0)
            copyStr(summary, text, summarySize);
    }

public:
    EmergencySystem()
    {
        hospCount = 0;
        fleetCount = 0;
        ruleCount = 0;
        arrivalCounter = 0;
        nextPatientId = 1001;
        lastPatientId = -1;
        lastPatientName[0] = '\0';
        lastAmbulanceName[0] = '\0';
        clearPath(lastRoute1);
        clearPath(lastRoute2);
    }

    void loadSampleData()
    {
        city.addVertex("Shaheb Bazar Junction", NT_JUNCTION);          //  0
        city.addVertex("Greater Road Junction", NT_JUNCTION);          //  1
        city.addVertex("Kazla Junction", NT_JUNCTION);                 //  2
        city.addVertex("Talaimari Junction", NT_JUNCTION);             //  3
        city.addVertex("Uposhohor Junction", NT_JUNCTION);             //  4
        city.addVertex("Binodpur Junction", NT_JUNCTION);              //  5
        city.addVertex("Ambulance Stn A (Shaheb Bazar)", NT_AMBULANCE);//  6
        city.addVertex("Ambulance Stn B (Kazla)", NT_AMBULANCE);       //  7
        city.addVertex("Ambulance Stn C (Uposhohor)", NT_AMBULANCE);   //  8
        city.addVertex("House: Sagarpara", NT_HOUSE);                  //  9
        city.addVertex("House: Binodpur Bazar", NT_HOUSE);             // 10
        city.addVertex("House: Kazla Residential", NT_HOUSE);          // 11
        city.addVertex("House: Hetem Khan", NT_HOUSE);                 // 12
        city.addVertex("House: Motihar", NT_HOUSE);                    // 13
        city.addVertex("House: Padma Residential", NT_HOUSE);          // 14
        city.addVertex("City General Hospital Gate", NT_HOSPITAL_GATE);// 15
        city.addVertex("Padma Central Hospital Gate", NT_HOSPITAL_GATE);//16
        city.addVertex("Barendra Medical Center Gate", NT_HOSPITAL_GATE);//17
        city.addVertex("House: Remote Char Village (cut off)", NT_HOUSE);//18
        city.addVertex("House: Talaimari Lane", NT_HOUSE);             // 19

        city.addEdge(0, 1, 1200);
        city.addEdge(0, 3, 900);
        city.addEdge(0, 6, 300);
        city.addEdge(0, 15, 700);
        city.addEdge(1, 2, 1500);
        city.addEdge(1, 4, 1100);
        city.addEdge(1, 16, 600);
        city.addEdge(2, 7, 400);
        city.addEdge(2, 5, 1300);
        city.addEdge(2, 11, 500);
        city.addEdge(2, 16, 1700);
        city.addEdge(3, 19, 400);
        city.addEdge(3, 4, 1000);
        city.addEdge(3, 9, 800);
        city.addEdge(4, 8, 350);
        city.addEdge(4, 17, 900);
        city.addEdge(4, 13, 1100);
        city.addEdge(5, 10, 600);
        city.addEdge(5, 17, 1400);
        city.addEdge(5, 12, 900);
        city.addEdge(9, 15, 1000);
        city.addEdge(12, 14, 700);
        city.addEdge(13, 14, 800);
        city.addEdge(14, 17, 1200);
        city.addEdge(10, 11, 1400);
        // (node 18 has no road on purpose: it is cut off)

        int h = newHospital("H1", "City General Hospital", 15);
        hospitals[h].addRoom(101, "Trauma", BED_EMERGENCY, 3, 3);
        hospitals[h].addRoom(102, "Trauma", BED_EMERGENCY, 2, 2);
        hospitals[h].addRoom(201, "General Medicine", BED_GENERAL_O2, 4, 4);
        hospitals[h].addRoom(202, "Pulmonology", BED_GENERAL_O2, 2, 2);
        hospitals[h].addRoom(301, "Critical Care", BED_ICU, 2, 2);
        hospitals[h].addRoom(302, "Critical Care", BED_ICU, 2, 1);
        hospitals[h].addRoom(303, "Cardiology", BED_CCU, 2, 0);
        int blood1[8] = {8, 2, 6, 0, 3, 0, 10, 0};
        setBloodStock(h, blood1);

        h = newHospital("H2", "Padma Central Hospital", 16);
        hospitals[h].addRoom(110, "Trauma", BED_EMERGENCY, 2, 2);
        hospitals[h].addRoom(210, "Neurology", BED_ICU, 2, 2);
        hospitals[h].addRoom(211, "Cardiology", BED_CCU, 2, 2);
        hospitals[h].addRoom(212, "General Medicine", BED_GENERAL_O2, 3, 3);
        hospitals[h].addRoom(310, "Critical Care", BED_ICU, 1, 1);
        int blood2[8] = {4, 0, 5, 1, 0, 0, 7, 2};
        setBloodStock(h, blood2);

        h = newHospital("H3", "Barendra Medical Center", 17);
        hospitals[h].addRoom(120, "Trauma", BED_EMERGENCY, 4, 4);
        hospitals[h].addRoom(220, "Cardiology", BED_CCU, 3, 3);
        hospitals[h].addRoom(221, "Pulmonology", BED_GENERAL_O2, 3, 3);
        hospitals[h].addRoom(222, "General Medicine", BED_GENERAL_O2, 4, 4);
        hospitals[h].addRoom(320, "Neurology", BED_ICU, 2, 2);
        hospitals[h].addRoom(321, "Critical Care", BED_ICU, 2, 2);
        int blood3[8] = {6, 3, 4, 2, 2, 0, 9, 0};
        setBloodStock(h, blood3);

        addAmbulance(1, "Ambulance A", 6);
        addAmbulance(2, "Ambulance B", 7);
        addAmbulance(3, "Ambulance C", 8);

        addRule("chest", "Cardiology", BED_CCU, 9);
        addRule("cardiac", "Cardiology", BED_CCU, 9);
        addRule("heart", "Cardiology", BED_CCU, 9);
        addRule("palpitation", "Cardiology", BED_CCU, 6);
        addRule("stroke", "Neurology", BED_ICU, 9);
        addRule("seizure", "Neurology", BED_ICU, 8);
        addRule("paralysis", "Neurology", BED_ICU, 8);
        addRule("headache", "Neurology", BED_EMERGENCY, 3);
        addRule("unconscious", "Critical Care", BED_ICU, 9);
        addRule("sepsis", "Critical Care", BED_ICU, 9);
        addRule("poison", "Critical Care", BED_ICU, 8);
        addRule("burn", "Critical Care", BED_ICU, 8);
        addRule("accident", "Trauma", BED_EMERGENCY, 7);
        addRule("bleeding", "Trauma", BED_EMERGENCY, 7);
        addRule("fracture", "Trauma", BED_EMERGENCY, 6);
        addRule("injury", "Trauma", BED_EMERGENCY, 6);
        addRule("breathing", "Pulmonology", BED_GENERAL_O2, 7);
        addRule("asthma", "Pulmonology", BED_GENERAL_O2, 7);
        addRule("oxygen", "Pulmonology", BED_GENERAL_O2, 6);
        addRule("cough", "Pulmonology", BED_GENERAL_O2, 3);
        addRule("fever", "General Medicine", BED_GENERAL_O2, 2);
        addRule("vomiting", "General Medicine", BED_GENERAL_O2, 2);
        addRule("diarrhea", "General Medicine", BED_GENERAL_O2, 2);
        addRule("pain", "General Medicine", BED_GENERAL_O2, 1);
    }

    //  'err' (optional) receives a short error message for the GUI
    int registerEmergency(const char name[], const char symptoms[], int bloodGroup,
                          int houseNode, int severity, char err[] = NULL)
    {
        printBanner("EMERGENCY CALL RECEIVED");

        if (name == NULL || name[0] == '\0')
        {
            printf("  [Input] ERROR: patient name is empty.\n");
            setError(err, "Patient name is empty.");
            return -1;
        }
        if (bloodGroup < 0 || bloodGroup >= BLOOD_GROUP_COUNT)
        {
            printf("  [Input] ERROR: invalid blood group.\n");
            setError(err, "Invalid blood group.");
            return -1;
        }
        if (!isHouse(houseNode))
        {
            printf("  [Input] ERROR: node %d is not a valid HOUSE location.\n", houseNode);
            setError(err, "Selected node is not a valid house location.");
            return -1;
        }
        if (severity < 1 || severity > 100)
        {
            printf("  [Input] ERROR: severity must be 1..100.\n");
            setError(err, "Severity must be between 1 and 100.");
            return -1;
        }
        if (triage.isFull())
        {
            printf("  [Triage] OVERFLOW: queue is full (%d). Call rejected.\n", triage.getCapacity());
            setError(err, "Triage queue is full (overflow).");
=======
    // Verify blood stock at the chosen hospital; reserve a unit or suggest a transfer.
    void reserveBloodFor(Patient& p, Hospital* H, const int* order, const int* hd, int k) {
        int donor = H->reserveBlood(p.bloodGroup);
        if (donor >= 0) {
            p.donorGroup = donor;
            std::cout << "  [Blood ] " << H->name << ": 1 unit of " << bloodName(donor) << " RESERVED for "
                      << bloodName(p.bloodGroup) << " patient"
                      << (donor != p.bloodGroup ? " (compatible substitute - exact group out of stock)" : "")
                      << ".\n";
            return;
        }
        std::cout << "  [Blood ] *** OUT OF STOCK *** at " << H->name << " for " << bloodName(p.bloodGroup)
                  << " (no compatible units).\n";
        for (int i = 0; i < k; i++) {                         // nearest other hospital with stock
            Hospital* O = hospitals[order[i]];
            if (O == H) continue;
            int d = O->findCompatibleBlood(p.bloodGroup);
            if (d >= 0) {
                std::cout << "          -> Request emergency transfer from " << O->name << " (" << hd[i] << " m away, "
                          << O->bloodUnits(d) << " units of " << bloodName(d) << " in stock).\n";
                return;
            }
        }
        std::cout << "          -> No hospital in reach has compatible blood. Escalate to central blood bank.\n";
    }

    // Full resource matching for one patient: nearest hospital with a suitable bed.
    bool allocateResources(Patient& p) {
        int* order = new int[hospCount]; int* hd = new int[hospCount];
        std::cout << "  [Search] Hospitals ranked by road distance from the patient's house (Dijkstra):\n";
        int k = rankHospitals(p.houseNode, order, hd, true);
        bool ok = false;
        if (k == 0) {
            std::cout << "  [Search] *** NO HOSPITAL IS REACHABLE from \"" << city.getName(p.houseNode) << "\" ***\n";
        } else {
            ok = bedPass(p, p.bedType, order, hd, k, false);
            if (!ok && p.bedType != BED_EMERGENCY) {
                std::cout << "  [Search] No " << bedTypeName(p.bedType) << " bed anywhere nearby. Trying an Emergency bed for stabilisation...\n";
                ok = bedPass(p, BED_EMERGENCY, order, hd, k, true);
            }
            if (!ok) std::cout << "  [Search] *** NO SUITABLE BED AVAILABLE IN ANY NEARBY HOSPITAL *** (patient is waitlisted)\n";
        }
        delete[] order; delete[] hd;
        return ok;
    }

    // Return a patient's bed and blood unit to the hospital database.
    void releaseResources(const Patient& p) {
        if (p.hospitalIdx >= 0) {
            Hospital* H = hospitals[p.hospitalIdx];
            H->rooms.updateAvailability(std::to_string(p.roomNumber), +1);
            if (p.donorGroup >= 0) H->releaseBlood(p.donorGroup);
        }
    }

    // Map free-text symptoms to a department and bed type using the hash table.
    // Tokenises the text and looks every word up.  O(L) average for L characters.
    bool classifySymptoms(const std::string& text, std::string& dept, int& bed, std::string& kw) {
        std::string low = toLower(text);
        int best = -1;
        size_t i = 0;
        while (i < low.size()) {
            if (!isalpha((unsigned char)low[i])) { i++; continue; }
            size_t j = i;
            while (j < low.size() && isalpha((unsigned char)low[j])) j++;
            SymptomRule* r = symptomTable.searchResource(low.substr(i, j - i));
            if (r && r->priority > best) { best = r->priority; dept = r->department; bed = r->bedType; kw = r->keyword; }
            i = j;
        }
        if (best < 0) { dept = "Trauma"; bed = BED_EMERGENCY; kw = "(none)"; return false; }
        return true;
    }

public:
    EmergencySystem(int heapCapacity = 50)
        : hospitals(new Hospital*[4]), hospCount(0), hospCap(4), hospitalIndex(8),
          fleet(new Ambulance[4]), fleetCount(0), fleetCap(4),
          triage(heapCapacity), symptomTable(32), arrivalCounter(0), nextPatientId(1001) {}

    ~EmergencySystem() {
        for (int i = 0; i < hospCount; i++) delete hospitals[i];
        delete[] hospitals;
        delete[] fleet;
    }

    // ======================================================================
    //  Sample data: city map, hospitals, ambulances, symptom rules
    // ======================================================================
    void loadSampleData() {
        // ---- city graph (vertex ids are fixed so they can be typed by the user)
        city.addVertex("Shaheb Bazar Junction",      NT_JUNCTION);   //  0
        city.addVertex("Greater Road Junction",      NT_JUNCTION);   //  1
        city.addVertex("Kazla Junction",             NT_JUNCTION);   //  2
        city.addVertex("Talaimari Junction",         NT_JUNCTION);   //  3
        city.addVertex("Uposhohor Junction",         NT_JUNCTION);   //  4
        city.addVertex("Binodpur Junction",          NT_JUNCTION);   //  5
        city.addVertex("Ambulance Stn A (Shaheb Bazar)", NT_AMBULANCE); //  6
        city.addVertex("Ambulance Stn B (Kazla)",    NT_AMBULANCE);  //  7
        city.addVertex("Ambulance Stn C (Uposhohor)",NT_AMBULANCE);  //  8
        city.addVertex("House: Sagarpara",           NT_HOUSE);      //  9
        city.addVertex("House: Binodpur Bazar",      NT_HOUSE);      // 10
        city.addVertex("House: Kazla Residential",   NT_HOUSE);      // 11
        city.addVertex("House: Hetem Khan",          NT_HOUSE);      // 12
        city.addVertex("House: Motihar",             NT_HOUSE);      // 13
        city.addVertex("House: Padma Residential",   NT_HOUSE);      // 14
        city.addVertex("City General Hospital Gate", NT_HOSPITAL_GATE);  // 15
        city.addVertex("Padma Central Hospital Gate",NT_HOSPITAL_GATE);  // 16
        city.addVertex("Barendra Medical Center Gate",NT_HOSPITAL_GATE); // 17
        city.addVertex("House: Remote Char Village (cut off)", NT_HOUSE);// 18  (isolated)
        city.addVertex("House: Talaimari Lane",      NT_HOUSE);      // 19

        city.addEdge(0, 1, 1200);  city.addEdge(0, 3, 900);   city.addEdge(0, 6, 300);
        city.addEdge(0, 15, 700);  city.addEdge(1, 2, 1500);  city.addEdge(1, 4, 1100);
        city.addEdge(1, 16, 600);  city.addEdge(2, 7, 400);   city.addEdge(2, 5, 1300);
        city.addEdge(2, 11, 500);  city.addEdge(2, 16, 1700); city.addEdge(3, 19, 400);
        city.addEdge(3, 4, 1000);  city.addEdge(3, 9, 800);   city.addEdge(4, 8, 350);
        city.addEdge(4, 17, 900);  city.addEdge(4, 13, 1100); city.addEdge(5, 10, 600);
        city.addEdge(5, 17, 1400); city.addEdge(5, 12, 900);  city.addEdge(9, 15, 1000);
        city.addEdge(12, 14, 700); city.addEdge(13, 14, 800); city.addEdge(14, 17, 1200);
        city.addEdge(10, 11, 1400);
        // vertex 18 deliberately has NO roads -> demonstrates "unreachable"

        // ---- Hospital H1 : City General Hospital
        Hospital* h1 = new Hospital("H1", "City General Hospital", 15);
        h1->addRoom(101, "Trauma",          BED_EMERGENCY,  3, 3);
        h1->addRoom(102, "Trauma",          BED_EMERGENCY,  2, 2);
        h1->addRoom(201, "General Medicine",BED_GENERAL_O2, 4, 4);
        h1->addRoom(202, "Pulmonology",     BED_GENERAL_O2, 2, 2);
        h1->addRoom(301, "Critical Care",   BED_ICU,        2, 2);
        h1->addRoom(302, "Critical Care",   BED_ICU,        2, 1);
        h1->addRoom(303, "Cardiology",      BED_CCU,        2, 0);      // CCU FULL
        int b1[8] = { 8, 2, 6, 0, 3, 0, 10, 0 };
        for (int g = 0; g < 8; g++) h1->setBlood(g, b1[g]);
        addHospital(h1);

        // ---- Hospital H2 : Padma Central Hospital
        Hospital* h2 = new Hospital("H2", "Padma Central Hospital", 16);
        h2->addRoom(110, "Trauma",          BED_EMERGENCY,  2, 2);
        h2->addRoom(210, "Neurology",       BED_ICU,        2, 2);
        h2->addRoom(211, "Cardiology",      BED_CCU,        2, 2);
        h2->addRoom(212, "General Medicine",BED_GENERAL_O2, 3, 3);
        h2->addRoom(310, "Critical Care",   BED_ICU,        1, 1);
        int b2[8] = { 4, 0, 5, 1, 0, 0, 7, 2 };
        for (int g = 0; g < 8; g++) h2->setBlood(g, b2[g]);
        addHospital(h2);

        // ---- Hospital H3 : Barendra Medical Center
        Hospital* h3 = new Hospital("H3", "Barendra Medical Center", 17);
        h3->addRoom(120, "Trauma",          BED_EMERGENCY,  4, 4);
        h3->addRoom(220, "Cardiology",      BED_CCU,        3, 3);
        h3->addRoom(221, "Pulmonology",     BED_GENERAL_O2, 3, 3);
        h3->addRoom(222, "General Medicine",BED_GENERAL_O2, 4, 4);
        h3->addRoom(320, "Neurology",       BED_ICU,        2, 2);
        h3->addRoom(321, "Critical Care",   BED_ICU,        2, 2);
        int b3[8] = { 6, 3, 4, 2, 2, 0, 9, 0 };
        for (int g = 0; g < 8; g++) h3->setBlood(g, b3[g]);
        addHospital(h3);

        // ---- ambulances
        addAmbulance(Ambulance(1, "Ambulance A", 6));
        addAmbulance(Ambulance(2, "Ambulance B", 7));
        addAmbulance(Ambulance(3, "Ambulance C", 8));

        // ---- symptom keyword rules (hash table)
        addRule("chest",   "Cardiology",       BED_CCU,        9);
        addRule("cardiac", "Cardiology",       BED_CCU,        9);
        addRule("heart",   "Cardiology",       BED_CCU,        9);
        addRule("palpitation","Cardiology",    BED_CCU,        6);
        addRule("stroke",  "Neurology",        BED_ICU,        9);
        addRule("seizure", "Neurology",        BED_ICU,        8);
        addRule("paralysis","Neurology",       BED_ICU,        8);
        addRule("headache","Neurology",        BED_EMERGENCY,  3);
        addRule("unconscious","Critical Care", BED_ICU,        9);
        addRule("sepsis",  "Critical Care",    BED_ICU,        9);
        addRule("poison",  "Critical Care",    BED_ICU,        8);
        addRule("burn",    "Critical Care",    BED_ICU,        8);
        addRule("accident","Trauma",           BED_EMERGENCY,  7);
        addRule("bleeding","Trauma",           BED_EMERGENCY,  7);
        addRule("fracture","Trauma",           BED_EMERGENCY,  6);
        addRule("injury",  "Trauma",           BED_EMERGENCY,  6);
        addRule("breathing","Pulmonology",     BED_GENERAL_O2, 7);
        addRule("asthma",  "Pulmonology",      BED_GENERAL_O2, 7);
        addRule("oxygen",  "Pulmonology",      BED_GENERAL_O2, 6);
        addRule("cough",   "Pulmonology",      BED_GENERAL_O2, 3);
        addRule("fever",   "General Medicine", BED_GENERAL_O2, 2);
        addRule("vomiting","General Medicine", BED_GENERAL_O2, 2);
        addRule("diarrhea","General Medicine", BED_GENERAL_O2, 2);
        addRule("pain",    "General Medicine", BED_GENERAL_O2, 1);
    }

    // ======================================================================
    //  WORKFLOW STEP 1-3 : emergency call -> resource match -> heap insert
    //  Returns the new patient id, or -1 if the call was rejected.
    // ======================================================================
    int registerEmergency(const std::string& name, const std::string& symptoms, int bloodGroup,
                          int houseNode, int severity) {
        printBanner("EMERGENCY CALL RECEIVED");
        // ---- validation (edge cases)
        if (name.empty()) { std::cout << "  [Input] ERROR: patient name is empty.\n"; return -1; }
        if (bloodGroup < 0 || bloodGroup >= BLOOD_GROUP_COUNT) { std::cout << "  [Input] ERROR: invalid blood group.\n"; return -1; }
        if (!city.isValid(houseNode) || city.getType(houseNode) != NT_HOUSE) {
            std::cout << "  [Input] ERROR: node " << houseNode << " is not a valid HOUSE location.\n"; return -1;
        }
        if (severity < 1 || severity > 100) { std::cout << "  [Input] ERROR: severity must be 1..100.\n"; return -1; }
        if (triage.isFull()) {
            std::cout << "  [Triage] OVERFLOW: queue is full (" << triage.getCapacity() << "). Call rejected - divert to another dispatch centre.\n";
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
            return -1;
        }

        Patient p;
<<<<<<< HEAD
        initPatient(p);
        p.id = nextPatientId;
        nextPatientId++;
        copyStr(p.name, name, 50);
        copyStr(p.symptoms, symptoms, 200);
        p.bloodGroup = bloodGroup;
        p.houseNode = houseNode;
        p.severity = severity;
        p.arrivalSeq = arrivalCounter;
        arrivalCounter++;

        printf("  Patient #%d: %s | Blood %s | Severity %d/100\n",
               p.id, p.name, bloodName(p.bloodGroup), p.severity);
        printf("  Location : %s (node %d)\n", city.getName(houseNode), houseNode);
        printf("  Symptoms : %s\n", p.symptoms);

        char keyword[32];
        bool matched = classifySymptoms(symptoms, p.department, p.bedType, keyword);
        printf("  [Triage] Symptom analysis: keyword '%s' -> Department: %s, required bed: %s%s\n",
               keyword, p.department, bedTypeName(p.bedType),
               (matched ? "" : "  (no keyword matched - defaulting to Emergency/Trauma)"));
=======
        p.id = nextPatientId++; p.name = name; p.symptoms = symptoms; p.bloodGroup = bloodGroup;
        p.houseNode = houseNode; p.severity = severity; p.arrivalSeq = arrivalCounter++;

        std::cout << "  Patient #" << p.id << ": " << p.name << " | Blood " << bloodName(p.bloodGroup)
                  << " | Severity " << p.severity << "/100\n";
        std::cout << "  Location : " << city.getName(houseNode) << " (node " << houseNode << ")\n";
        std::cout << "  Symptoms : " << p.symptoms << "\n";

        std::string kw;
        bool matched = classifySymptoms(symptoms, p.department, p.bedType, kw);
        std::cout << "  [Triage] Symptom analysis: keyword '" << kw << "' -> Department: " << p.department
                  << ", required bed: " << bedTypeName(p.bedType) << (matched ? "" : "  (no keyword matched - defaulting to Emergency/Trauma)") << "\n";
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5

        allocateResources(p);

        triage.insert(p);
<<<<<<< HEAD
        printf("  [Queue ] Patient #%d inserted into the Max-Heap triage queue (size %d/%d).\n",
               p.id, triage.size(), triage.getCapacity());
        return p.id;
    }

    //  DISPATCH the most critical patient
    //  'summary' (optional) receives a text report for the GUI
    bool dispatchNext(char summary[] = NULL, int summarySize = 0)
    {
        char msg[3072];
        Patient top;

        printBanner("DISPATCH - MOST CRITICAL PATIENT FIRST");

        if (!triage.peekMax(top))
        {
            printf("  [Dispatch] Queue is empty - nothing to dispatch.\n");
            setSummary(summary, summarySize, "Triage queue is empty - nothing to dispatch.");
            return false;
        }

        int dist[MAX_VERTICES];
        int parent[MAX_VERTICES];
        int availCount = 0;
        int best = -1;

        city.dijkstraAll(top.houseNode, dist, parent);
        for (int i = 0; i < fleetCount; i++)
        {
            if (!fleet[i].available)
                continue;
            availCount++;
            int d = dist[fleet[i].stationNode];
            if (d < INF_DIST && (best < 0 || d < dist[fleet[best].stationNode]))
                best = i;
        }

        if (availCount == 0)
        {
            printf("  [Dispatch] All ambulances are busy. Patient #%d (%s, severity %d) stays at FRONT.\n",
                   top.id, top.name, top.severity);
            sprintf(msg, "All ambulances are currently busy.\nPatient #%d (%s, severity %d) remains at the front of the queue.",
                    top.id, top.name, top.severity);
            setSummary(summary, summarySize, msg);
=======
        std::cout << "  [Queue ] Patient #" << p.id << " inserted into the Max-Heap triage queue (size "
                  << triage.size() << "/" << triage.getCapacity() << ").\n";
        return p.id;
    }

    // ======================================================================
    //  WORKFLOW STEP 4 : extract the most critical patient and compute routes
    // ======================================================================
    bool dispatchNext() {
        printBanner("DISPATCH - MOST CRITICAL PATIENT FIRST");
        Patient top;
        if (!triage.peekMax(top)) {
            std::cout << "  [Dispatch] Queue is empty - nothing to dispatch.\n";
            return false;
        }

        // ---- find the nearest AVAILABLE ambulance (one Dijkstra from the house)
        int n = city.vertexCount();
        int* dist = new int[n]; int* par = new int[n];
        city.dijkstraAll(top.houseNode, dist, par);
        int availCount = 0, best = -1;
        for (int i = 0; i < fleetCount; i++) {
            if (!fleet[i].available) continue;
            availCount++;
            int d = dist[fleet[i].stationNode];
            if (d < INF_DIST && (best < 0 || d < dist[fleet[best].stationNode])) best = i;
        }
        delete[] dist; delete[] par;

        if (availCount == 0) {
            std::cout << "  [Dispatch] All ambulances are busy. Patient #" << top.id << " (" << top.name
                      << ", severity " << top.severity << ") stays at the FRONT of the queue.\n";
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
            return false;
        }

        Patient p;
<<<<<<< HEAD
        triage.extractMax(p);
        printf("  [Heap  ] extractMax() -> Patient #%d %s (severity %d)\n", p.id, p.name, p.severity);

        if (best < 0)
        {
            printf("  [Dispatch] *** No available ambulance can reach \"%s\" (no road connection). ***\n",
                   city.getName(p.houseNode));
            sprintf(msg, "No available ambulance can reach \"%s\" (no road path).\nPatient #%d (%s) referred for air/manual rescue.",
                    city.getName(p.houseNode), p.id, p.name);
            setSummary(summary, summarySize, msg);
=======
        triage.extractMax(p);                          // remove the highest-severity patient
        std::cout << "  [Heap  ] extractMax() -> Patient #" << p.id << " " << p.name << " (severity " << p.severity << ")\n";

        if (best < 0) {
            std::cout << "  [Dispatch] *** No available ambulance can reach \"" << city.getName(p.houseNode)
                      << "\" (no road connection). ***\n"
                      << "             Patient #" << p.id << " removed from queue and REFERRED for manual/air rescue.\n";
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
            releaseResources(p);
            return false;
        }

<<<<<<< HEAD
        if (p.hospitalIdx < 0)
        {
            printf("  [Retry ] Patient has no bed yet - re-checking hospitals...\n");
            allocateResources(p);
        }

        int hospital = -1;
        bool admissionPending = false;

        if (p.hospitalIdx >= 0)
            hospital = p.hospitalIdx;
        else
        {
            int order[MAX_HOSPITALS];
            int hd[MAX_HOSPITALS];
            int k = rankHospitals(p.houseNode, order, hd, false);
            if (k > 0)
            {
                hospital = order[0];
                admissionPending = true;
            }
        }

        if (hospital < 0)
        {
            printf("  [Dispatch] *** No hospital reachable from the patient. Patient #%d REFERRED. ***\n", p.id);
            sprintf(msg, "No hospital reachable from patient #%d (%s). Referred for air/manual rescue.",
                    p.id, p.name);
            setSummary(summary, summarySize, msg);
=======
        // ---- no bed yet?  retry the resource search (beds may have been freed)
        if (p.hospitalIdx < 0) {
            std::cout << "  [Retry ] Patient has no bed yet - re-checking hospitals...\n";
            allocateResources(p);
        }

        // ---- choose the destination hospital
        Hospital* H = nullptr;
        bool admissionPending = false;
        if (p.hospitalIdx >= 0) {
            H = hospitals[p.hospitalIdx];
        } else {
            int* order = new int[hospCount]; int* hd = new int[hospCount];
            int k = rankHospitals(p.houseNode, order, hd, false);
            if (k > 0) { H = hospitals[order[0]]; admissionPending = true; }
            delete[] order; delete[] hd;
        }
        if (!H) {
            std::cout << "  [Dispatch] *** No hospital reachable from the patient. Patient #" << p.id
                      << " REFERRED for manual/air rescue. ***\n";
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
            releaseResources(p);
            return false;
        }

<<<<<<< HEAD
        Hospital &H = hospitals[hospital];
        Ambulance &A = fleet[best];

        PathResult r1, r2, r3;
        clearPath(r3);
        city.dijkstraShortestPath(A.stationNode, p.houseNode, r1);       // ambulance -> patient
        city.dijkstraShortestPath(p.houseNode, H.cityGateNode, r2);      // patient -> hospital gate
        if (!admissionPending)
            H.indoorRoute(p.roomNumber, r3);                              // gate -> room

        A.available = false;
        A.patientId = p.id;

        // remember the routes for the GUI map
        lastPatientId = p.id;
        copyStr(lastPatientName, p.name, 50);
        copyStr(lastAmbulanceName, A.name, 30);
        lastRoute1 = r1;
        lastRoute2 = r2;

        char text1[512];
        char text2[512];
        char text3[512];
        city.formatPath(r1, text1, 512);
        city.formatPath(r2, text2, 512);
        if (!admissionPending)
            H.indoor.formatPath(r3, text3, 512);
        else
            copyStr(text3, "Not assigned (no bed)", 512);

        int indoorDistance = 0;
        if (!admissionPending)
            indoorDistance = r3.distance;

        printf("\n  PATIENT    : #%d %s | Severity %d | Blood %s\n", p.id, p.name, p.severity, bloodName(p.bloodGroup));
        printf("  PROBLEM    : %s  [%s]\n", p.symptoms, p.department);
        printf("  HOSPITAL   : %s\n", H.name);
        if (admissionPending)
            printf("  BED        : *** NONE AVAILABLE - admission pending, diverted to nearest hospital ***\n");
        else
            printf("  BED / ROOM : Room %d - %s bed (reserved)\n", p.roomNumber, bedTypeName(p.allocatedBed));
        if (p.donorGroup >= 0)
            printf("  BLOOD      : 1 unit of %s reserved\n", bloodName(p.donorGroup));
        else if (!admissionPending)
            printf("  BLOOD      : *** NOT RESERVED - out of stock; arrange emergency transfer ***\n");
        printf("  AMBULANCE  : %s (from %s)\n\n", A.name, city.getName(A.stationNode));
        printf("  ROUTE 1  Ambulance -> Patient   : %d m (~%d min)\n           %s\n", r1.distance, etaMinutes(r1.distance), text1);
        printf("  ROUTE 2  Patient -> Hospital    : %d m (~%d min)\n           %s\n", r2.distance, etaMinutes(r2.distance), text2);
        printf("  ROUTE 3  Main Gate -> Room %d (indoor) : %d m on foot\n           %s\n",
               p.roomNumber, indoorDistance, text3);

        if (summary != NULL && summarySize > 0)
        {
            char bedLine[128];
            char bloodLine[128];

            if (admissionPending)
                strcpy(bedLine, "NONE AVAILABLE (admission pending - diverted to nearest hospital)");
            else
                sprintf(bedLine, "Room %d - %s bed (reserved)", p.roomNumber, bedTypeName(p.allocatedBed));

            if (p.donorGroup >= 0)
                sprintf(bloodLine, "1 unit of %s reserved", bloodName(p.donorGroup));
            else
                strcpy(bloodLine, "Out of stock at hospital (transfer required)");

            snprintf(msg, sizeof(msg),
                     "DISPATCHED PATIENT #%d: %s\r\n"
                     "Severity   : %d / 100   |   Blood: %s\r\n"
                     "Symptoms   : %s  [%s]\r\n"
                     "Ambulance  : %s (from %s)\r\n"
                     "Hospital   : %s\r\n"
                     "Bed / Room : %s\r\n"
                     "Blood Bank : %s\r\n\r\n"
                     "ROUTE 1 (Ambulance -> Patient): %d m (~%d min)\r\n  %s\r\n\r\n"
                     "ROUTE 2 (Patient -> Hospital): %d m (~%d min)\r\n  %s\r\n\r\n"
                     "ROUTE 3 (Gate -> Room %d): %d m on foot\r\n  %s",
                     p.id, p.name, p.severity, bloodName(p.bloodGroup),
                     p.symptoms, p.department,
                     A.name, city.getName(A.stationNode),
                     H.name,
                     bedLine,
                     bloodLine,
                     r1.distance, etaMinutes(r1.distance), text1,
                     r2.distance, etaMinutes(r2.distance), text2,
                     p.roomNumber, indoorDistance, text3);
            setSummary(summary, summarySize, msg);
=======
        // ---- the three shortest paths (Dijkstra)
        Ambulance& A = fleet[best];
        PathResult r1, r2, r3;
        city.dijkstraShortestPath(A.stationNode, p.houseNode, r1);   // ambulance -> patient
        city.dijkstraShortestPath(p.houseNode, H->cityGateNode, r2); // patient -> hospital
        if (!admissionPending) H->indoorRoute(p.roomNumber, r3);     // main gate -> room

        A.available = false; A.patientId = p.id;

        std::cout << "\n  PATIENT    : #" << p.id << " " << p.name << " | Severity " << p.severity << " | Blood " << bloodName(p.bloodGroup) << "\n";
        std::cout << "  PROBLEM    : " << p.symptoms << "  [" << p.department << "]\n";
        std::cout << "  HOSPITAL   : " << H->name << "\n";
        if (admissionPending)
            std::cout << "  BED        : *** NONE AVAILABLE - admission pending, patient is diverted to the nearest hospital ***\n";
        else
            std::cout << "  BED / ROOM : Room " << p.roomNumber << " - " << bedTypeName(p.allocatedBed) << " bed (reserved)\n";
        if (p.donorGroup >= 0) std::cout << "  BLOOD      : 1 unit of " << bloodName(p.donorGroup) << " reserved\n";
        else if (!admissionPending) std::cout << "  BLOOD      : *** NOT RESERVED - out of stock at this hospital; arrange emergency transfer ***\n";
        std::cout << "  AMBULANCE  : " << A.name << " (from " << city.getName(A.stationNode) << ")\n\n";

        std::cout << "  ROUTE 1  Ambulance -> Patient   : " << r1.distance << " m (~" << etaMinutes(r1.distance) << " min)\n";
        std::cout << "           " << city.pathToString(r1) << "\n";
        std::cout << "  ROUTE 2  Patient -> Hospital    : " << (r2.reachable ? std::to_string(r2.distance) + " m (~" + std::to_string(etaMinutes(r2.distance)) + " min)" : std::string("UNREACHABLE")) << "\n";
        std::cout << "           " << city.pathToString(r2) << "\n";
        if (!admissionPending) {
            std::cout << "  ROUTE 3  Main Gate -> Room " << p.roomNumber << " (indoor) : " << r3.distance << " m on foot\n";
            std::cout << "           " << H->indoor.pathToString(r3) << "\n";
        } else {
            std::cout << "  ROUTE 3  Main Gate -> Room      : not assigned (no bed)\n";
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
        }
        return true;
    }

<<<<<<< HEAD
    //  Other actions
    bool updateSeverity(int id, int newSeverity)
    {
        Patient before;
        bool found = triage.search(id, before);

        if (!triage.updateSeverity(id, newSeverity))
            return false;

        printf("  [Triage] Patient #%d (%s) severity %d -> %d  (heap re-ordered)\n",
               id, (found ? before.name : ""), before.severity, newSeverity);
        return true;
    }

    bool cancelEmergency(int id)
    {
        Patient p;
        if (!triage.removeById(id, &p))
            return false;

        releaseResources(p);
        printf("  [Triage] Call #%d (%s) cancelled; bed and blood released.\n", id, p.name);
        return true;
    }

    bool completeMission(int ambulanceId)
    {
        for (int i = 0; i < fleetCount; i++)
        {
            if (fleet[i].id == ambulanceId)
            {
                if (fleet[i].available)
                {
                    printf("  [Fleet ] %s is already available.\n", fleet[i].name);
                    return false;
                }
                fleet[i].available = true;
                fleet[i].patientId = -1;
                printf("  [Fleet ] %s completed its mission and is AVAILABLE again.\n", fleet[i].name);
                return true;
            }
        }
        printf("  [Fleet ] NOT FOUND: ambulance %d.\n", ambulanceId);
        return false;
    }

    int findHospital(const char id[])
    {
        return hospitalIndex.searchKey(id);
    }

    bool updateBedAvailability(const char hospId[], int roomNumber, int delta)
    {
        int h = findHospital(hospId);
        if (h == -1)
        {
            printf("  [DB] NOT FOUND: hospital '%s'.\n", hospId);
            return false;
        }
        bool ok = hospitals[h].changeBeds(roomNumber, delta);
        if (ok)
            printf("  [DB] %s, room %d: free beds changed by %s%d.\n",
                   hospitals[h].name, roomNumber, (delta > 0 ? "+" : ""), delta);
        return ok;
    }

    bool updateBloodStock(const char hospId[], int group, int delta)
    {
        int h = findHospital(hospId);
        if (h == -1)
        {
            printf("  [DB] NOT FOUND: hospital '%s'.\n", hospId);
            return false;
        }
        if (group < 0 || group >= BLOOD_GROUP_COUNT)
        {
            printf("  [DB] ERROR: invalid blood group.\n");
            return false;
        }
        bool ok = hospitals[h].changeBlood(group, delta);
        if (ok)
            printf("  [DB] %s: %s stock changed by %s%d (now %d).\n",
                   hospitals[h].name, bloodName(group), (delta > 0 ? "+" : ""), delta,
                   hospitals[h].bloodUnits(group));
        return ok;
    }

    void drainBeds(int bedType)
    {
        for (int i = 0; i < hospCount; i++)
            hospitals[i].drainBeds(bedType);
        printf("  [Test  ] All %s beds in every hospital are now FULL.\n", bedTypeName(bedType));
    }

    //  Console display helpers
    void showQueue()
    {
        printBanner("TRIAGE QUEUE (Max-Heap, highest severity first)");
        triage.display();
        printf("  Queue size: %d/%d\n", triage.size(), triage.getCapacity());
    }

    void showHospitals()
    {
        printBanner("HOSPITAL RESOURCES AND BLOOD BANK (Hash Tables)");
        for (int i = 0; i < hospCount; i++)
            hospitals[i].displayInventory();
    }

    void showAmbulances()
    {
        printBanner("AMBULANCE FLEET");
        for (int i = 0; i < fleetCount; i++)
        {
            if (fleet[i].available)
                printf("  %d. %-13s%-34sAVAILABLE\n", fleet[i].id, fleet[i].name, city.getName(fleet[i].stationNode));
            else
                printf("  %d. %-13s%-34sBUSY (patient #%d)\n", fleet[i].id, fleet[i].name,
                       city.getName(fleet[i].stationNode), fleet[i].patientId);
        }
    }

    void showMap()
    {
        printBanner("CITY ROAD NETWORK (Graph: node(distance))");
        city.display();
    }

    void showSymptomTable()
    {
        printBanner("SYMPTOM -> DEPARTMENT RULES (Hash Table)");
        for (int i = 0; i < ruleCount; i++)
            printf("  %-13s -> %-17s%-18s priority %d\n", rules[i].keyword, rules[i].department,
                   bedTypeName(rules[i].bedType), rules[i].priority);
        symptomTable.displayStats();
    }

    void showHouseNodes()
    {
        printf("  House locations you can use:\n");
        for (int i = 0; i < city.vertexCount(); i++)
            if (city.getType(i) == NT_HOUSE)
                printf("    %2d = %s\n", i, city.getName(i));
    }

    void showShortestPath(int a, int b)
    {
        PathResult r;
        char text[512];

        if (!city.dijkstraShortestPath(a, b, r))
            return;
        if (!r.reachable)
        {
            printf("  No road path between node %d and node %d (UNREACHABLE).\n", a, b);
            return;
        }
        city.formatPath(r, text, 512);
        printf("  Shortest distance: %d m (~%d min)\n  %s\n", r.distance, etaMinutes(r.distance), text);
    }

    //  Small read-only helpers for the GUI
    int queueSize()
    {
        return triage.size();
    }

    int queueCapacity()
    {
        return triage.getCapacity();
    }

    int getSortedQueue(Patient out[], int maxOut)
    {
        return triage.getSortedPatients(out, maxOut);
    }

    bool findQueuedPatient(int id, Patient &out)
    {
        return triage.search(id, out);
    }

    bool isHouse(int v)
    {
        return city.isValid(v) && city.getType(v) == NT_HOUSE;
    }

    int ruleTableSize()
    {
        return symptomTable.size();
    }
=======
    // ======================================================================
    //  Queue / resource maintenance
    // ======================================================================
    bool updateSeverity(int id, int newSeverity) {
        Patient before;
        bool found = triage.search(id, before);
        if (!triage.updateSeverity(id, newSeverity)) return false;
        std::cout << "  [Triage] Patient #" << id << " (" << (found ? before.name : "") << ") severity "
                  << before.severity << " -> " << newSeverity << "  (heap re-ordered)\n";
        return true;
    }

    bool cancelEmergency(int id) {
        Patient p;
        if (!triage.removeById(id, &p)) return false;
        releaseResources(p);
        std::cout << "  [Triage] Call #" << id << " (" << p.name << ") cancelled; bed and blood released.\n";
        return true;
    }

    bool completeMission(int ambulanceId) {
        for (int i = 0; i < fleetCount; i++) {
            if (fleet[i].id == ambulanceId) {
                if (fleet[i].available) { std::cout << "  [Fleet ] " << fleet[i].name << " is already available.\n"; return false; }
                fleet[i].available = true; fleet[i].patientId = -1;
                std::cout << "  [Fleet ] " << fleet[i].name << " completed its mission and is AVAILABLE again.\n";
                return true;
            }
        }
        std::cout << "  [Fleet ] NOT FOUND: ambulance " << ambulanceId << ".\n";
        return false;
    }

    Hospital* findHospital(const std::string& id) const {
        Hospital** h = hospitalIndex.searchResource(id);
        return h ? *h : nullptr;
    }

    bool updateBedAvailability(const std::string& hospId, int roomNumber, int delta) {
        Hospital* H = findHospital(hospId);
        if (!H) { std::cout << "  [DB] NOT FOUND: hospital '" << hospId << "'.\n"; return false; }
        bool ok = H->rooms.updateAvailability(std::to_string(roomNumber), delta);
        if (ok) std::cout << "  [DB] " << H->name << ", room " << roomNumber << ": free beds changed by " << (delta > 0 ? "+" : "") << delta << ".\n";
        return ok;
    }

    bool updateBloodStock(const std::string& hospId, int group, int delta) {
        Hospital* H = findHospital(hospId);
        if (!H) { std::cout << "  [DB] NOT FOUND: hospital '" << hospId << "'.\n"; return false; }
        if (group < 0 || group >= BLOOD_GROUP_COUNT) { std::cout << "  [DB] ERROR: invalid blood group.\n"; return false; }
        bool ok = H->blood.updateAvailability(bloodName(group), delta);
        if (ok) std::cout << "  [DB] " << H->name << ": " << bloodName(group) << " stock changed by " << (delta > 0 ? "+" : "") << delta
                          << " (now " << H->bloodUnits(group) << ").\n";
        return ok;
    }

    void drainBeds(int bedType) {
        for (int i = 0; i < hospCount; i++) hospitals[i]->drainBeds(bedType);
        std::cout << "  [Test  ] All " << bedTypeName(bedType) << " beds in every hospital are now FULL.\n";
    }

    // ---- display helpers
    void showQueue() const {
        printBanner("TRIAGE QUEUE (Max-Heap, highest severity first)");
        triage.display();
        std::cout << "  Queue size: " << triage.size() << "/" << triage.getCapacity() << "\n";
    }
    void showHospitals() const {
        printBanner("HOSPITAL RESOURCES AND BLOOD BANK (Hash Tables)");
        for (int i = 0; i < hospCount; i++) hospitals[i]->displayInventory();
    }
    void showAmbulances() const {
        printBanner("AMBULANCE FLEET");
        for (int i = 0; i < fleetCount; i++)
            std::cout << "  " << fleet[i].id << ". " << std::left << std::setw(13) << fleet[i].name << std::setw(34)
                      << city.getName(fleet[i].stationNode) << std::right
                      << (fleet[i].available ? "AVAILABLE" : "BUSY (patient #" + std::to_string(fleet[i].patientId) + ")") << "\n";
    }
    void showMap() const {
        printBanner("CITY ROAD NETWORK (Graph adjacency list: node(distance))");
        city.display();
    }
    void showSymptomTable() const {
        printBanner("SYMPTOM -> DEPARTMENT RULES (Hash Table)");
        symptomTable.displayInventory();
        symptomTable.displayStats();
    }
    void showHouseNodes() const {
        std::cout << "  House locations you can use:\n";
        for (int i = 0; i < city.vertexCount(); i++)
            if (city.getType(i) == NT_HOUSE) std::cout << "    " << std::setw(2) << i << " = " << city.getName(i) << "\n";
    }
    // Free shortest-path query on the city map (for the menu).
    void showShortestPath(int a, int b) const {
        PathResult r;
        if (!city.dijkstraShortestPath(a, b, r)) return;
        if (!r.reachable) { std::cout << "  No road path between node " << a << " and node " << b << " (UNREACHABLE).\n"; return; }
        std::cout << "  Shortest distance: " << r.distance << " m (~" << etaMinutes(r.distance) << " min)\n  " << city.pathToString(r) << "\n";
    }
    int  queueSize() const { return triage.size(); }
    bool isHouse(int v) const { return city.isValid(v) && city.getType(v) == NT_HOUSE; }
    Graph& cityGraph() { return city; }
<<<<<<< HEAD

    // ---- accessors used by the desktop GUI (gui_main.cpp)
    int        hospitalCount() const { return hospCount; }
    Hospital*  hospitalAt(int i) const { return (i >= 0 && i < hospCount) ? hospitals[i] : nullptr; }
    int        ambulanceCount() const { return fleetCount; }
    const Ambulance* ambulanceAt(int i) const { return (i >= 0 && i < fleetCount) ? &fleet[i] : nullptr; }
    int        nodeCount() const { return city.vertexCount(); }
    const std::string& nodeName(int v) const { return city.getName(v); }
    int        nodeType(int v) const { return city.getType(v); }
    bool       queuedPatient(int id, Patient& out) const { return triage.search(id, out); }
=======
>>>>>>> 9ed872a38b28ccfdda850cd9ab6ff54eb5b9510f
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
};

#endif
