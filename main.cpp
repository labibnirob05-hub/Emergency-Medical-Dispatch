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
        return true;
    }
}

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

    testHeapEdgeCases();
    testGraphEdgeCases(sys);
    testHashEdgeCases();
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
        }
    }
}

int main(int argc, char *argv[])
{
    if (argc > 1 && strcmp(argv[1], "--demo") == 0)
        runDemo();
    else
        interactive();
    return 0;
}
