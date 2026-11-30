#include <iostream>
#include <string>
#include <limits>
#include "Patient.h"
#include "MaxHeap.h"
#include "Graph.h"
#include "HashTable.h"

using namespace std;

const int GATE_NODE = 100;
const int MAX_PATIENTS = 100;

// Beginner-friendly symptom-to-department rule set.
// This is a classroom simulation, not medical advice or a real clinical triage tool.
string chooseDepartment(string symptoms) {
    // Lowercase the text using basic character comparisons.
    for (int i = 0; i < (int)symptoms.length(); i++) {
        if (symptoms[i] >= 'A' && symptoms[i] <= 'Z')
            symptoms[i] = symptoms[i] - 'A' + 'a';
    }

    if (symptoms.find("chest") != string::npos ||
        symptoms.find("heart") != string::npos)
        return "Cardiology";
    if (symptoms.find("breath") != string::npos ||
        symptoms.find("asthma") != string::npos)
        return "Emergency";
    if (symptoms.find("head") != string::npos ||
        symptoms.find("brain") != string::npos)
        return "Neurology";
    if (symptoms.find("broken") != string::npos ||
        symptoms.find("bone") != string::npos ||
        symptoms.find("fracture") != string::npos)
        return "Orthopedics";
    return "Emergency";
}

string chooseBedType(int severity) {
    if (severity >= 90) return "ICU";
    if (severity >= 75) return "CCU";
    if (severity >= 50) return "Emergency";
    return "General";
}

void printPatient(const Patient &p) {
    cout << "Patient ID: " << p.id << "\n"
         << "Name: " << p.name << "\n"
         << "Symptoms: " << p.symptoms << "\n"
         << "Blood group: " << p.bloodGroup << "\n"
         << "Severity: " << p.severity << "\n"
         << "Location node: " << p.locationNode << "\n"
         << "Department: " << p.department << "\n"
         << "Bed type: " << p.bedType << "\n"
         << "Room: " << p.roomNumber << "\n";
}

int main() {
    cout << "====================================================\n";
    cout << " Emergency Medical Dispatch and Hospital Resources\n";
    cout << " CSE 2103 Data Structures Lab - Learning Simulation\n";
    cout << "====================================================\n";

    MaxHeap waitingPatients(MAX_PATIENTS);
    HashTable hospitalRooms(17);
    Graph roadAndIndoorMap(30);

    // Blood stock uses a fixed array, not an STL container.
    const int bloodTypeCount = 8;
    string bloodTypes[bloodTypeCount] =
        {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};
    int bloodUnits[bloodTypeCount] = {4, 2, 3, 2, 2, 1, 5, 2};

    // Example hospital rooms. A room is allocated only if it is free and
    // a doctor is marked available.
    hospitalRooms.insertResource(HospitalRoom(204, "Cardiology", "CCU", true, true));
    hospitalRooms.insertResource(HospitalRoom(205, "Cardiology", "ICU", true, true));
    hospitalRooms.insertResource(HospitalRoom(302, "Neurology", "ICU", true, true));
    hospitalRooms.insertResource(HospitalRoom(108, "Orthopedics", "General", true, true));
    hospitalRooms.insertResource(HospitalRoom(109, "Orthopedics", "Emergency", true, true));
    hospitalRooms.insertResource(HospitalRoom(101, "Emergency", "Emergency", true, true));
    hospitalRooms.insertResource(HospitalRoom(102, "Emergency", "General", true, true));
    hospitalRooms.insertResource(HospitalRoom(206, "Cardiology", "General", false, true));

    // Outdoor nodes: 1, 2, 3 are ambulance locations/road junctions.
    // Node 100 is the hospital main gate. Indoor nodes 201-204 etc. are
    // simplified corridor/department destinations.
    roadAndIndoorMap.addVertex(1);
    roadAndIndoorMap.addVertex(2);
    roadAndIndoorMap.addVertex(3);
    roadAndIndoorMap.addVertex(GATE_NODE);
    roadAndIndoorMap.addVertex(201); // Emergency corridor
    roadAndIndoorMap.addVertex(204); // Cardiology room
    roadAndIndoorMap.addVertex(205); // Cardiology ICU
    roadAndIndoorMap.addVertex(302); // Neurology room
    roadAndIndoorMap.addVertex(108); // Orthopedics room
    roadAndIndoorMap.addVertex(109); // Orthopedics emergency room
    roadAndIndoorMap.addVertex(101); // Emergency room
    roadAndIndoorMap.addVertex(102); // Emergency general room

    // Outdoor edges: costs can represent minutes or distance units.
    roadAndIndoorMap.addEdge(1, 2, 4);
    roadAndIndoorMap.addEdge(2, 3, 3);
    roadAndIndoorMap.addEdge(3, GATE_NODE, 5);
    roadAndIndoorMap.addEdge(2, GATE_NODE, 8);
    roadAndIndoorMap.addEdge(1, GATE_NODE, 15);

    // Indoor corridor edges.
    roadAndIndoorMap.addEdge(GATE_NODE, 201, 2);
    roadAndIndoorMap.addEdge(201, 204, 3);
    roadAndIndoorMap.addEdge(201, 205, 4);
    roadAndIndoorMap.addEdge(201, 302, 5);
    roadAndIndoorMap.addEdge(201, 108, 3);
    roadAndIndoorMap.addEdge(201, 109, 2);
    roadAndIndoorMap.addEdge(201, 101, 1);
    roadAndIndoorMap.addEdge(201, 102, 2);

    Ambulance ambulance1(1, 1);
    int nextPatientId = 1001;
    int choice = -1;

    while (choice != 0) {
        cout << "\n\nMAIN MENU\n";
        cout << "1. Receive emergency call and register patient\n";
        cout << "2. Dispatch highest-severity waiting patient\n";
        cout << "3. Display waiting patients\n";
        cout << "4. Update a waiting patient's severity\n";
        cout << "5. Display hospital room inventory\n";
        cout << "6. Display blood bank inventory\n";
        cout << "7. Run edge-case demonstrations\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a menu number.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            Patient p;
            p.id = nextPatientId++;

            cout << "Patient name: ";
            getline(cin, p.name);
            cout << "Symptoms/problem: ";
            getline(cin, p.symptoms);
            cout << "Blood group (A+, A-, B+, B-, AB+, AB-, O+, O-): ";
            getline(cin, p.bloodGroup);
            cout << "Location node (example 1, 2, or 3): ";
            cin >> p.locationNode;
            cout << "Severity score (1-100): ";
            cin >> p.severity;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (p.name.empty()) {
                cout << "Name cannot be empty. Patient registration cancelled.\n";
                continue;
            }
            if (p.severity < 1 || p.severity > 100) {
                cout << "Invalid severity. Use a value from 1 to 100.\n";
                continue;
            }

            p.department = chooseDepartment(p.symptoms);
            p.bedType = chooseBedType(p.severity);
            p.roomNumber = -1;

            cout << "\nDepartment suggested by simple keyword matching: "
                 << p.department << "\n";
            cout << "Required bed type from severity rule: " << p.bedType << "\n";

            HospitalRoom room;
            if (hospitalRooms.allocateRoom(p.department, p.bedType, room)) {
                p.roomNumber = room.roomNumber;
                cout << "Room allocated: " << room.roomNumber << "\n";
            } else {
                cout << "WARNING: No free room with an available doctor matches "
                     << p.department << " / " << p.bedType << ".\n";
                cout << "Patient is NOT added to the dispatch heap until a room is assigned.\n";
                cout << "You may update room availability in the code and restart.\n";
                continue;
            }

            bool bloodTypeKnown = false;
            bool bloodAvailable = false;
            for (int i = 0; i < bloodTypeCount; i++) {
                if (bloodTypes[i] == p.bloodGroup) {
                    bloodTypeKnown = true;
                    if (bloodUnits[i] > 0) {
                        bloodAvailable = true;
                        bloodUnits[i]--;
                    }
                    break;
                }
            }
            if (!bloodTypeKnown) {
                cout << "WARNING: Blood group not recognized; inventory not changed.\n";
            } else if (bloodAvailable) {
                cout << "Blood bank check: " << p.bloodGroup
                     << " available. One unit reserved in this simulation.\n";
            } else {
                cout << "WARNING: Blood group " << p.bloodGroup
                     << " is out of stock. Continue with dispatch planning.\n";
            }

            if (waitingPatients.insert(p)) {
                cout << "\nPatient registered and added to priority heap.\n";
                printPatient(p);
            } else {
                hospitalRooms.releaseRoom(p.roomNumber);
                cout << "Queue full. Room reservation released.\n";
            }
        } else if (choice == 2) {
            Patient p;
            if (!waitingPatients.extractMax(p)) continue;

            cout << "\nDispatching highest-priority patient:\n";
            printPatient(p);
            cout << "\nOutdoor route: ambulance node " << ambulance1.currentNode
                 << " to hospital gate " << GATE_NODE << "\n";
            bool outdoorOk = roadAndIndoorMap.dijkstraShortestPath(
                ambulance1.currentNode, GATE_NODE);

            cout << "\nIndoor route: hospital gate " << GATE_NODE
                 << " to assigned room node " << p.roomNumber << "\n";
            bool indoorOk = roadAndIndoorMap.dijkstraShortestPath(
                GATE_NODE, p.roomNumber);

            if (outdoorOk && indoorOk) {
                cout << "Dispatch route computed successfully.\n";
            } else {
                cout << "WARNING: At least one route is unreachable. Check graph edges.\n";
            }
            ambulance1.currentNode = GATE_NODE;
            cout << "Simulation note: ambulance is now at the hospital gate.\n";
        } else if (choice == 3) {
            waitingPatients.display();
        } else if (choice == 4) {
            int id, severity;
            cout << "Patient ID: ";
            cin >> id;
            cout << "New severity (1-100): ";
            cin >> severity;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (waitingPatients.updateSeverity(id, severity))
                cout << "Severity updated successfully.\n";
        } else if (choice == 5) {
            hospitalRooms.displayInventory();
        } else if (choice == 6) {
            cout << "\nBlood bank inventory (units):\n";
            for (int i = 0; i < bloodTypeCount; i++)
                cout << bloodTypes[i] << ": " << bloodUnits[i] << "\n";
        } else if (choice == 7) {
            cout << "\n--- Edge-case demonstrations ---\n";
            Patient emptyPatient;
            MaxHeap emptyHeap(2);
            emptyHeap.extractMax(emptyPatient); // Underflow test
            emptyHeap.insert(emptyPatient);
            emptyHeap.insert(emptyPatient);
            emptyHeap.insert(emptyPatient);     // Overflow test
            HospitalRoom missingRoom;
            if (!hospitalRooms.searchResource(999, missingRoom))
                cout << "Search test: room 999 not found (handled correctly).\n";
            cout << "Unreachable route test (node 1 to nonexistent node 999):\n";
            roadAndIndoorMap.dijkstraShortestPath(1, 999);
            cout << "For no-bed test, reserve/occupy all rooms for a department/bed type.\n";
            cout << "For blood-out-of-stock test, set a bloodUnits entry to 0 in main.cpp.\n";
        } else if (choice == 0) {
            cout << "Exiting system. Goodbye.\n";
        } else {
            cout << "Unknown menu choice. Please try again.\n";
        }
    }

    return 0;
}
