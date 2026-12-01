<<<<<<< HEAD
// main.cpp - console menu and demo
// build: g++ -Wall -o dispatch main.cpp
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "EmergencySystem.h"

EmergencySystem liveSystem;     // used by the menu
EmergencySystem demoSystem;     // used by the demonstration

bool readLine(const char prompt[], char text[], int maxLength)
{
    printf("%s", prompt);
    if (fgets(text, maxLength, stdin) == NULL)
        return false;

    // remove the new line at the end
    int len = (int)strlen(text);
    while (len > 0 && (text[len - 1] == '\n' || text[len - 1] == '\r'))
    {
        text[len - 1] = '\0';
        len--;
    }
    return true;
}

bool readInt(const char prompt[], int &value)
{
    char text[64];

    while (true)
    {
        if (!readLine(prompt, text, 64))
            return false;

        char *end;
        long number = strtol(text, &end, 10);
        if (text[0] == '\0' || *end != '\0')
        {
            printf("  Please enter a whole number.\n");
            continue;
        }
        value = (int)number;
=======
// ============================================================================
//  Emergency Medical Dispatch, Triage, and Hospital Resource Management System
//  CSE 2103 - Data Structures Lab                                 Group 01
//
//  main.cpp : interactive menu  +  automated end-to-end demonstration
//
//  Build :  g++ -std=c++11 -Wall -Wextra -o dispatch main.cpp
//  Run   :  ./dispatch            (interactive menu)
//           ./dispatch --demo     (full automatic demonstration + edge cases)
// ============================================================================
#include <iostream>
#include <string>
#include <cstdlib>
#include <cstring>
#include "EmergencySystem.h"

// ----------------------------------------------------------------- input utils
static bool readLine(const std::string& prompt, std::string& out) {
    std::cout << prompt;
    if (!std::getline(std::cin, out)) return false;      // EOF
    return true;
}
static bool readInt(const std::string& prompt, int& out) {
    std::string s;
    for (;;) {
        if (!readLine(prompt, s)) return false;
        char* end = nullptr;
        long v = strtol(s.c_str(), &end, 10);
        if (s.empty() || *end != '\0') { std::cout << "  Please enter a whole number.\n"; continue; }
        out = (int)v;
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
        return true;
    }
}

<<<<<<< HEAD
Patient makePatient(int id, const char name[], int severity, int seq)
{
    Patient p;
    initPatient(p);
    p.id = id;
    copyStr(p.name, name, 50);
    p.severity = severity;
    p.arrivalSeq = seq;
    p.bloodGroup = 0;
    copyStr(p.department, "Test", 32);
    return p;
}

void testHeapEdgeCases()
{
    printBanner("EDGE-CASE TESTS 1/3 : MAX-HEAP");

    MaxHeap heap(3);                      // a very small heap: capacity 3
    Patient out;

    // empty heap
    heap.extractMax(out);
    heap.peekMax(out);

    // overflow: the 4th insert must fail
    heap.insert(makePatient(1, "Alpha", 40, 1));
    heap.insert(makePatient(2, "Bravo", 90, 2));
    heap.insert(makePatient(3, "Charlie", 65, 3));
    heap.insert(makePatient(4, "Delta", 99, 4));

    // update a severity: Alpha jumps to the top
    heap.updateSeverity(1, 100);
    heap.peekMax(out);
    printf("  root is now: %s (severity %d)\n", out.name, out.severity);

    // empty it, then extract again
    while (heap.extractMax(out))
    {
    }
    heap.extractMax(out);
}

void testGraphEdgeCases(EmergencySystem &sys)
{
    printBanner("EDGE-CASE TESTS 2/3 : GRAPH + DIJKSTRA");

    Graph g;
    PathResult r;
    char text[256];

    // empty graph
    g.dijkstraShortestPath(0, 1, r);

    int a = g.addVertex("A", NT_JUNCTION);
    int b = g.addVertex("B", NT_JUNCTION);
    int c = g.addVertex("C", NT_JUNCTION);
    int d = g.addVertex("D (island)", NT_JUNCTION);
    g.addEdge(a, b, 100);
    g.addEdge(b, c, 20);
    g.addEdge(a, c, 150);

    // A -> B -> C (120 m) is shorter than A -> C (150 m)
    g.dijkstraShortestPath(a, c, r);
    g.formatPath(r, text, 256);
    printf("  %s = %d m\n", text, r.distance);

    // D has no road
    g.dijkstraShortestPath(a, d, r);
    printf("  reachable = %s\n", (r.reachable ? "yes" : "NO"));

    // the cut-off village in the real city map
    sys.showShortestPath(0, 18);
}

void testHashEdgeCases()
{
    printBanner("EDGE-CASE TESTS 3/3 : HASH TABLE");

    HashTable table;
    for (int i = 0; i < 40; i++)
    {
        char key[16];
        sprintf(key, "key%d", i);
        table.insertKey(key, i);
    }
    table.insertKey("key5", 99);          // duplicate key is rejected
    printf("  search key7  -> %d\n", table.searchKey("key7"));
    printf("  search nokey -> %d  (-1 means not found)\n", table.searchKey("nokey"));
    table.displayStats();
}

void runDemo()
{
    EmergencySystem &sys = demoSystem;
    sys.loadSampleData();

    sys.showAmbulances();
    sys.showHospitals();

    sys.registerEmergency("Rahim Uddin", "severe chest pain and sweating", 0, 9, 92);
    sys.registerEmergency("Ayesha Khatun", "road accident, heavy bleeding", 6, 11, 78);
    sys.registerEmergency("Karim Hossain", "stroke, face drooping", 5, 13, 85);

    sys.showQueue();
    sys.dispatchNext();
    sys.dispatchNext();
=======
// ============================================================================
//  Data-structure edge-case tests (heap / graph / hash table in isolation)
// ============================================================================
static Patient makePatient(int id, const char* name, int sev, long seq) {
    Patient p; p.id = id; p.name = name; p.severity = sev; p.arrivalSeq = seq;
    p.bloodGroup = 0; p.department = "Test";
    return p;
}

static void testHeapEdgeCases() {
    printBanner("EDGE-CASE TESTS 1/3 : MAX-HEAP");
    MaxHeap h(3);
    std::cout << "Test: extractMax()/peekMax() on an EMPTY heap\n";
    Patient out;
    h.extractMax(out);
    h.peekMax(out);

    std::cout << "Test: fill the heap (capacity 3), then insert a 4th patient (OVERFLOW)\n";
    h.insert(makePatient(1, "Alpha", 40, 1));
    h.insert(makePatient(2, "Bravo", 90, 2));
    h.insert(makePatient(3, "Charlie", 65, 3));
    h.insert(makePatient(4, "Delta", 99, 4));

    std::cout << "Test: duplicate patient id and invalid severity\n";
    MaxHeap h2(5);
    h2.insert(makePatient(7, "Echo", 50, 1));
    h2.insert(makePatient(7, "Echo-again", 60, 2));
    h2.insert(makePatient(8, "Foxtrot", 0, 3));
    h2.insert(makePatient(9, "Golf", 101, 4));

    std::cout << "Test: updateSeverity() with unknown id / invalid severity\n";
    h.updateSeverity(555, 80);
    h.updateSeverity(1, 150);
    std::cout << "Test: removeById() with unknown id\n";
    h.removeById(555);

    std::cout << "Test: updateSeverity(1, 100) must move Alpha to the root\n";
    h.updateSeverity(1, 100);
    h.peekMax(out);
    std::cout << "  root is now: " << out.name << " (severity " << out.severity << ")\n";

    std::cout << "Test: tie-break - equal severity, earlier arrival first\n";
    MaxHeap h3(5);
    h3.insert(makePatient(21, "Second-call", 70, 2));
    h3.insert(makePatient(20, "First-call", 70, 1));
    h3.extractMax(out);
    std::cout << "  first extracted: " << out.name << "\n";

    std::cout << "Test: drain the heap, then extract once more (UNDERFLOW)\n";
    while (h.extractMax(out)) {}
    h.extractMax(out);
}

static void testGraphEdgeCases(EmergencySystem& sys) {
    printBanner("EDGE-CASE TESTS 2/3 : GRAPH + DIJKSTRA");
    Graph g;
    PathResult r;
    std::cout << "Test: Dijkstra on an EMPTY graph\n";
    g.dijkstraShortestPath(0, 1, r);

    int a = g.addVertex("A", NT_JUNCTION), b = g.addVertex("B", NT_JUNCTION);
    int c = g.addVertex("C", NT_JUNCTION), d = g.addVertex("D (island)", NT_JUNCTION);
    std::cout << "Test: invalid vertex, negative weight, self-loop, duplicate edge\n";
    g.addEdge(a, 99, 10);
    g.addEdge(a, b, -5);
    g.addEdge(a, a, 5);
    g.addEdge(a, b, 100);
    g.addEdge(a, b, 100);                 // duplicate
    g.addEdge(b, c, 20);
    g.addEdge(a, c, 150);                 // longer direct road: Dijkstra must prefer A-B-C

    std::cout << "Test: shortest path A -> C must be 120 m via B (not 150 m direct)\n";
    g.dijkstraShortestPath(a, c, r);
    std::cout << "  " << g.pathToString(r) << "  = " << r.distance << " m\n";

    std::cout << "Test: update edge weight, path should change to the direct road\n";
    g.updateEdgeWeight(a, b, 500);
    g.dijkstraShortestPath(a, c, r);
    std::cout << "  " << g.pathToString(r) << "  = " << r.distance << " m\n";

    std::cout << "Test: UNREACHABLE target (D has no roads)\n";
    g.dijkstraShortestPath(a, d, r);
    std::cout << "  reachable = " << (r.reachable ? "yes" : "NO") << "\n";
    std::cout << "Test: invalid source vertex / remove a missing edge\n";
    g.dijkstraShortestPath(42, c, r);
    g.removeEdge(a, d);

    std::cout << "Test: source == target -> distance 0\n";
    g.dijkstraShortestPath(b, b, r);
    std::cout << "  " << g.pathToString(r) << "  = " << r.distance << " m\n";

    std::cout << "Test: city map - Shaheb Bazar (0) to the cut-off village (18)\n";
    sys.showShortestPath(0, 18);
}

static void testHashEdgeCases() {
    printBanner("EDGE-CASE TESTS 3/3 : HASH TABLE");
    HashTable<BloodRecord> t(2);
    BloodRecord a; a.group = 0; a.units = 5;
    BloodRecord b; b.group = 1; b.units = 2;
    std::cout << "Test: insert, then insert the SAME key again (DUPLICATE)\n";
    t.insertResource("A+", a);
    t.insertResource("A+", a);
    std::cout << "Test: search for a MISSING key\n";
    std::cout << "  searchResource(\"Z+\") -> " << (t.searchResource("Z+") ? "found" : "nullptr (not found)") << "\n";
    std::cout << "Test: updateAvailability beyond stock (UNDERFLOW: 5 units, remove 9)\n";
    t.updateAvailability("A+", -9);
    std::cout << "Test: updateAvailability on a MISSING key / removeResource on a MISSING key\n";
    t.updateAvailability("Q-", +1);
    t.removeResource("Q-");
    std::cout << "Test: bed OVERFLOW (a room with 2 total beds cannot have 3 free)\n";
    HashTable<Room> rooms;
    Room r; r.roomNumber = 101; r.totalBeds = 2; r.freeBeds = 2; r.department = "Trauma";
    rooms.insertResource("101", r);
    rooms.updateAvailability("101", +1);
    std::cout << "Test: 40 inserts into a tiny table force automatic re-hashing\n";
    HashTable<BloodRecord> big(2);
    for (int i = 0; i < 40; i++) { BloodRecord x; x.group = i % 8; x.units = i; big.insertResource("key" + std::to_string(i), x); }
    big.displayStats();
    std::cout << "Test: every key is still found after re-hashing -> "
              << (big.searchResource("key0") && big.searchResource("key39") ? "OK" : "FAILED") << "\n";
    std::cout << "Test: removeResource(\"key5\") then search\n";
    big.removeResource("key5");
    std::cout << "  search after delete -> " << (big.searchResource("key5") ? "found" : "not found (OK)") << "\n";
}

// ============================================================================
//  Automatic end-to-end demonstration
// ============================================================================
static void runDemo() {
    EmergencySystem sys(50);
    sys.loadSampleData();

    printBanner("PART A - SYSTEM STATE AT START OF SHIFT");
    sys.showAmbulances();
    sys.showHospitals();

    printBanner("PART B - INCOMING EMERGENCY CALLS");
    sys.registerEmergency("Rahim Uddin",    "severe chest pain and sweating",   0, 9,  92); // A+  Sagarpara
    sys.registerEmergency("Ayesha Khatun",  "road accident, heavy bleeding",    6, 11, 78); // O+  Kazla
    sys.registerEmergency("Karim Hossain",  "stroke, face drooping, slurred speech", 5, 13, 85); // AB- Motihar
    sys.registerEmergency("Sultana Razia",  "difficulty breathing, asthma",     7, 10, 60); // O-  Binodpur
    sys.registerEmergency("Jamal Sheikh",   "high fever and vomiting",          3, 14, 30); // B-  Padma Res.
    sys.registerEmergency("Anwar Hossain",  "found unconscious after a fall",   0, 18, 70); // A+  cut-off village
    sys.showQueue();

    printBanner("PART C - CONDITION WORSENS: DYNAMIC RE-PRIORITISATION");
    sys.updateSeverity(1005, 95);       // Jamal: 30 -> 95
    sys.updateSeverity(9999, 50);       // unknown id
    sys.showQueue();

    printBanner("PART D - DISPATCH CYCLE");
    sys.dispatchNext();                 // Jamal (95)
    sys.dispatchNext();                 // Rahim (92)
    sys.dispatchNext();                 // Karim (85)
    sys.dispatchNext();                 // all ambulances busy
    sys.completeMission(1);
    sys.dispatchNext();                 // Ayesha (78)
    sys.completeMission(2);
    sys.dispatchNext();                 // Anwar (70) -> unreachable
    sys.dispatchNext();                 // Sultana (60)
    sys.dispatchNext();                 // queue empty -> underflow message
    sys.showQueue();

    printBanner("PART E - RESOURCE EXHAUSTION SCENARIOS");
    sys.completeMission(1); sys.completeMission(2); sys.completeMission(3);
    std::cout << "\n-- E1: every CCU bed is full, cardiac patient arrives --\n";
    sys.drainBeds(BED_CCU);
    sys.registerEmergency("Ruhul Amin", "heart attack, chest pain", 2, 9, 88);
    std::cout << "\n-- E2: every Emergency bed is full too, trauma patient arrives --\n";
    sys.drainBeds(BED_EMERGENCY);
    sys.registerEmergency("Nasrin Akter", "accident with fracture", 1, 12, 75);
    sys.showQueue();
    std::cout << "\n-- E3: dispatch the cardiac patient, then a bed is freed for the waitlisted patient --\n";
    sys.dispatchNext();
    sys.updateBedAvailability("H2", 110, +1);        // a trauma bed becomes free
    sys.dispatchNext();                               // retry succeeds
    std::cout << "\n-- E4: cancel a call and release its resources --\n";
    sys.completeMission(1); sys.completeMission(2); sys.completeMission(3);
    int id = sys.registerEmergency("Tania Begum", "fever and cough", 4, 19, 40);
    sys.cancelEmergency(id);
    sys.cancelEmergency(id);                          // already cancelled -> not found
    std::cout << "\n-- E5: invalid input handling --\n";
    sys.registerEmergency("", "pain", 0, 9, 50);
    sys.registerEmergency("Bad Node", "pain", 0, 3, 50);       // node 3 is a junction
    sys.registerEmergency("Bad Severity", "pain", 0, 9, 500);
    sys.updateBloodStock("H9", 0, +1);                         // unknown hospital
    sys.updateBloodStock("H1", 7, -5);                         // O- underflow
    sys.showHospitals();
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5

    testHeapEdgeCases();
    testGraphEdgeCases(sys);
    testHashEdgeCases();
<<<<<<< HEAD
}

void emergencyCallDialog(EmergencySystem &sys)
{
    char name[50];
    char symptoms[200];
    char bloodText[16];
    int house;
    int severity;

    printBanner("NEW EMERGENCY CALL");

    if (!readLine("  Patient name            : ", name, 50))
        return;
    if (!readLine("  Symptoms / problem      : ", symptoms, 200))
        return;
    if (!readLine("  Blood group (A+ ... O-) : ", bloodText, 16))
        return;

    int group = bloodIndex(bloodText);
    if (group < 0)
    {
        printf("  Invalid blood group.\n");
        return;
    }

    sys.showHouseNodes();
    if (!readInt("  House location node id  : ", house))
        return;
    if (!readInt("  Severity score (1-100)  : ", severity))
        return;

    sys.registerEmergency(name, symptoms, group, house, severity);
}

void interactive()
{
    EmergencySystem &sys = liveSystem;
    sys.loadSampleData();

    while (true)
    {
        printBanner("EMERGENCY MEDICAL DISPATCH - MAIN MENU");
        printf("   1. Register emergency call\n");
        printf("   2. Dispatch most critical patient\n");
        printf("   3. View triage queue\n");
        printf("   4. Update a patient's severity\n");
        printf("   5. Cancel an emergency call\n");
        printf("   6. View hospital inventory and blood banks\n");
        printf("   7. Update bed availability\n");
        printf("   8. Update blood stock\n");
        printf("   9. View city road network\n");
        printf("  10. View ambulance fleet / complete a mission\n");
        printf("  11. View symptom -> department rules\n");
        printf("  12. Shortest path between two map nodes\n");
        printf("  13. Run the full automatic demonstration\n");
        printf("   0. Exit\n");

        int choice;
        int a;
        int b;
        char text[32];

        if (!readInt("  Choice: ", choice))
            return;

        if (choice == 1)
        {
            emergencyCallDialog(sys);
        }
        else if (choice == 2)
        {
            sys.dispatchNext();
        }
        else if (choice == 3)
        {
            sys.showQueue();
        }
        else if (choice == 4)
        {
            if (readInt("  Patient id: ", a) && readInt("  New severity (1-100): ", b))
                sys.updateSeverity(a, b);
        }
        else if (choice == 5)
        {
            if (readInt("  Patient id to cancel: ", a))
                sys.cancelEmergency(a);
        }
        else if (choice == 6)
        {
            sys.showHospitals();
        }
        else if (choice == 7)
        {
            if (readLine("  Hospital id (H1/H2/H3): ", text, 32) &&
                    readInt("  Room number: ", a) &&
                    readInt("  Delta (+/-): ", b))
                sys.updateBedAvailability(text, a, b);
        }
        else if (choice == 8)
        {
            char bloodText[16];
            if (readLine("  Hospital id (H1/H2/H3): ", text, 32) &&
                    readLine("  Blood group: ", bloodText, 16) &&
                    readInt("  Delta (+/-): ", b))
                sys.updateBloodStock(text, bloodIndex(bloodText), b);
        }
        else if (choice == 9)
        {
            sys.showMap();
        }
        else if (choice == 10)
        {
            sys.showAmbulances();
            if (readInt("  Ambulance id to complete (0 = none): ", a) && a != 0)
                sys.completeMission(a);
        }
        else if (choice == 11)
        {
            sys.showSymptomTable();
        }
        else if (choice == 12)
        {
            sys.showMap();
            if (readInt("  From node: ", a) && readInt("  To node: ", b))
                sys.showShortestPath(a, b);
        }
        else if (choice == 13)
        {
            runDemo();
            return;
        }
        else if (choice == 0)
        {
            printf("  Goodbye.\n");
            return;
        }
        else
        {
            printf("  Unknown option.\n");
=======

    printBanner("END OF DEMONSTRATION");
}

// ============================================================================
//  Interactive menu
// ============================================================================
static void emergencyCallDialog(EmergencySystem& sys) {
    std::string name, symptoms, bg;
    int house, sev;
    printBanner("NEW EMERGENCY CALL");
    if (!readLine("  Patient name            : ", name)) return;
    if (!readLine("  Symptoms / problem      : ", symptoms)) return;
    if (!readLine("  Blood group (A+ ... O-) : ", bg)) return;
    int g = bloodIndex(bg);
    if (g < 0) { std::cout << "  Invalid blood group.\n"; return; }
    sys.showHouseNodes();
    if (!readInt("  House location node id  : ", house)) return;
    if (!readInt("  Severity score (1-100)  : ", sev)) return;
    sys.registerEmergency(name, symptoms, g, house, sev);
}

static void interactive() {
    EmergencySystem sys(50);
    sys.loadSampleData();
    for (;;) {
        printBanner("EMERGENCY MEDICAL DISPATCH - MAIN MENU");
        std::cout << "   1. Register emergency call (triage + hospital/bed/blood match)\n"
                     "   2. Dispatch most critical patient (extract-max + routes)\n"
                     "   3. View triage queue\n"
                     "   4. Update a patient's severity\n"
                     "   5. Cancel an emergency call\n"
                     "   6. View hospital inventory and blood banks\n"
                     "   7. Update bed availability\n"
                     "   8. Update blood stock\n"
                     "   9. View city road network\n"
                     "  10. View ambulance fleet / complete a mission\n"
                     "  11. View symptom -> department rules\n"
                     "  12. Shortest path between two map nodes\n"
                     "  13. Run the full automatic demonstration\n"
                     "   0. Exit\n";
        int c;
        if (!readInt("  Choice: ", c)) return;
        int a, b, d; std::string s;
        switch (c) {
            case 1:  emergencyCallDialog(sys); break;
            case 2:  sys.dispatchNext(); break;
            case 3:  sys.showQueue(); break;
            case 4:
                if (readInt("  Patient id: ", a) && readInt("  New severity (1-100): ", b)) sys.updateSeverity(a, b);
                break;
            case 5:
                if (readInt("  Patient id to cancel: ", a)) sys.cancelEmergency(a);
                break;
            case 6:  sys.showHospitals(); break;
            case 7:
                if (readLine("  Hospital id (H1/H2/H3): ", s) && readInt("  Room number: ", a) &&
                    readInt("  Change in free beds (+/-): ", b)) sys.updateBedAvailability(s, a, b);
                break;
            case 8:
                if (readLine("  Hospital id (H1/H2/H3): ", s)) {
                    std::string bg;
                    if (readLine("  Blood group: ", bg) && readInt("  Change in units (+/-): ", b))
                        sys.updateBloodStock(s, bloodIndex(bg), b);
                }
                break;
            case 9:  sys.showMap(); break;
            case 10:
                sys.showAmbulances();
                if (readInt("  Ambulance id to mark as 'mission complete' (0 = none): ", a) && a != 0) sys.completeMission(a);
                break;
            case 11: sys.showSymptomTable(); break;
            case 12:
                sys.showMap();
                if (readInt("  From node: ", a) && readInt("  To node: ", d)) sys.showShortestPath(a, d);
                break;
            case 13: runDemo(); return;
            case 0:  std::cout << "  Goodbye.\n"; return;
            default: std::cout << "  Unknown option.\n";
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
        }
    }
}

<<<<<<< HEAD
int main(int argc, char *argv[])
{
    if (argc > 1 && strcmp(argv[1], "--demo") == 0)
        runDemo();
    else
        interactive();
=======
int main(int argc, char** argv) {
    if (argc > 1 && std::strcmp(argv[1], "--demo") == 0) runDemo();
    else interactive();
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
    return 0;
}
