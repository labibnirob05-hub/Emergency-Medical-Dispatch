// main.cpp
#include <iostream>
#include <string>
#include <limits>

using namespace std;

const int MAX_PATIENTS = 100;
const int MAX_NODES = 50;
const int MAX_BLOOD_TYPES = 8;
const int INF = 1000000000;

// -------------------- Patient and related data --------------------

class Patient {
public:
    int id;
    string name;
    string symptoms;
    string bloodGroup;
    int severity;
    int locationNode;

    Patient() : id(0), severity(0), locationNode(0) {}
};

class Ambulance {
public:
    int id;
    int locationNode;
    bool available;

    Ambulance() : id(0), locationNode(0), available(true) {}
};

class HospitalRoom {
public:
    string department;
    string bedType;
    int roomNumber;
    bool available;
};

// -------------------- Custom max-heap --------------------

class MaxHeap {
private:
    Patient items[MAX_PATIENTS];
    int count;

    void swapPatients(int a, int b) {
        Patient temp = items[a];
        items[a] = items[b];
        items[b] = temp;
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (items[parent].severity >= items[index].severity)
                break;
            swapPatients(parent, index);
            index = parent;
        }
    }

    void heapifyDown(int index) {
        while (true) {
            int largest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;

            if (left < count &&
                items[left].severity > items[largest].severity)
                largest = left;
            if (right < count &&
                items[right].severity > items[largest].severity)
                largest = right;

            if (largest == index)
                break;

            swapPatients(index, largest);
            index = largest;
        }
    }

public:
    MaxHeap() : count(0) {}

    bool insert(const Patient& patient) {
        if (count == MAX_PATIENTS) {
            cout << "Heap full: cannot add patient.\n";
            return false;
        }
        items[count] = patient;
        heapifyUp(count);
        ++count;
        return true;
    }

    bool extractMax(Patient& result) {
        if (count == 0) {
            cout << "Heap underflow: no patients to dispatch.\n";
            return false;
        }
        result = items[0];
        --count;
        if (count > 0) {
            items[0] = items[count];
            heapifyDown(0);
        }
        return true;
    }

    bool peekMax(Patient& result) const {
        if (count == 0)
            return false;
        result = items[0];
        return true;
    }

    bool updateSeverity(int patientId, int newSeverity) {
        for (int i = 0; i < count; ++i) {
            if (items[i].id == patientId) {
                int oldSeverity = items[i].severity;
                items[i].severity = newSeverity;
                if (newSeverity > oldSeverity)
                    heapifyUp(i);
                else
                    heapifyDown(i);
                return true;
            }
        }
        return false;
    }

    void display() const {
        if (count == 0) {
            cout << "No patients waiting.\n";
            return;
        }
        cout << "Waiting patients (heap order):\n";
        for (int i = 0; i < count; ++i)
            cout << "  ID " << items[i].id << ", "
                 << items[i].name << ", severity "
                 << items[i].severity << '\n';
    }
};

// -------------------- Custom graph with linked adjacency lists --------------------

class Graph {
private:
    struct Edge {
        int to;
        int weight;
        Edge* next;
        Edge(int destination, int distance)
            : to(destination), weight(distance), next(NULL) {}
    };

    Edge* heads[MAX_NODES];
    int nodeCount;

public:
    Graph() : nodeCount(0) {
        for (int i = 0; i < MAX_NODES; ++i)
            heads[i] = NULL;
    }

    ~Graph() {
        for (int i = 0; i < MAX_NODES; ++i) {
            Edge* current = heads[i];
            while (current != NULL) {
                Edge* old = current;
                current = current->next;
                delete old;
            }
        }
    }

    bool addVertex() {
        if (nodeCount == MAX_NODES)
            return false;
        ++nodeCount;
        return true;
    }

    bool addEdge(int from, int to, int weight) {
        if (from < 0 || to < 0 || from >= nodeCount ||
            to >= nodeCount || weight < 0)
            return false;

        Edge* a = new Edge(to, weight);
        a->next = heads[from];
        heads[from] = a;

        // The demonstration map is undirected.
        Edge* b = new Edge(from, weight);
        b->next = heads[to];
        heads[to] = b;
        return true;
    }

    bool dijkstraShortestPath(int source, int target,
                              int& distance, string& path) const {
        if (source < 0 || target < 0 ||
            source >= nodeCount || target >= nodeCount)
            return false;

        int dist[MAX_NODES];
        int previous[MAX_NODES];
        bool visited[MAX_NODES];

        for (int i = 0; i < nodeCount; ++i) {
            dist[i] = INF;
            previous[i] = -1;
            visited[i] = false;
        }
        dist[source] = 0;

        // Simple-array Dijkstra: beginner-friendly, no priority_queue.
        for (int step = 0; step < nodeCount; ++step) {
            int best = -1;
            for (int i = 0; i < nodeCount; ++i) {
                if (!visited[i] &&
                    (best == -1 || dist[i] < dist[best]))
                    best = i;
            }

            if (best == -1 || dist[best] == INF)
                break;

            visited[best] = true;
            for (Edge* edge = heads[best]; edge != NULL;
                 edge = edge->next) {
                if (dist[best] + edge->weight < dist[edge->to]) {
                    dist[edge->to] = dist[best] + edge->weight;
                    previous[edge->to] = best;
                }
            }
        }

        if (dist[target] == INF)
            return false;

        distance = dist[target];

        int reversePath[MAX_NODES];
        int length = 0;
        for (int node = target; node != -1; node = previous[node])
            reversePath[length++] = node;

        path = "";
        for (int i = length - 1; i >= 0; --i) {
            path += to_string(reversePath[i]);
            if (i > 0)
                path += " -> ";
        }
        return true;
    }
};

// -------------------- Custom hash table for hospital rooms --------------------

class HashTable {
private:
    struct Entry {
        HospitalRoom room;
        Entry* next;
        Entry(const HospitalRoom& value) : room(value), next(NULL) {}
    };

    static const int TABLE_SIZE = 17;
    Entry* buckets[TABLE_SIZE];

    int hashRoom(int roomNumber) const {
        int value = roomNumber % TABLE_SIZE;
        return value < 0 ? value + TABLE_SIZE : value;
    }

public:
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i)
            buckets[i] = NULL;
    }

    ~HashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            Entry* current = buckets[i];
            while (current != NULL) {
                Entry* old = current;
                current = current->next;
                delete old;
            }
        }
    }

    bool insertResource(const HospitalRoom& room) {
        int index = hashRoom(room.roomNumber);
        for (Entry* e = buckets[index]; e != NULL; e = e->next) {
            if (e->room.roomNumber == room.roomNumber)
                return false; // Room number already exists.
        }
        Entry* entry = new Entry(room);
        entry->next = buckets[index];
        buckets[index] = entry;
        return true;
    }

    HospitalRoom* searchResource(int roomNumber) {
        int index = hashRoom(roomNumber);
        for (Entry* e = buckets[index]; e != NULL; e = e->next) {
            if (e->room.roomNumber == roomNumber)
                return &e->room;
        }
        return NULL;
    }

    bool updateAvailability(int roomNumber, bool isAvailable) {
        HospitalRoom* room = searchResource(roomNumber);
        if (room == NULL)
            return false;
        room->available = isAvailable;
        return true;
    }

    HospitalRoom* findAvailableRoom(const string& department) {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            for (Entry* e = buckets[i]; e != NULL; e = e->next) {
                if (e->room.department == department &&
                    e->room.available)
                    return &e->room;
            }
        }
        return NULL;
    }

    void displayInventory() const {
        cout << "\nHospital room inventory:\n";
        bool any = false;
        for (int i = 0; i < TABLE_SIZE; ++i) {
            for (Entry* e = buckets[i]; e != NULL; e = e->next) {
                any = true;
                cout << "  Room " << e->room.roomNumber
                     << " | " << e->room.department
                     << " | " << e->room.bedType
                     << " | " << (e->room.available ? "Free" : "Occupied")
                     << '\n';
            }
        }
        if (!any)
            cout << "  No room records.\n";
    }
};

// -------------------- Blood bank --------------------

class BloodBank {
private:
    string types[MAX_BLOOD_TYPES] = {
        "A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"
    };
    int units[MAX_BLOOD_TYPES];

public:
    BloodBank() {
        for (int i = 0; i < MAX_BLOOD_TYPES; ++i)
            units[i] = 0;
    }

    bool setStock(const string& type, int amount) {
        for (int i = 0; i < MAX_BLOOD_TYPES; ++i) {
            if (types[i] == type && amount >= 0) {
                units[i] = amount;
                return true;
            }
        }
        return false;
    }

    bool hasStock(const string& type) const {
        for (int i = 0; i < MAX_BLOOD_TYPES; ++i)
            if (types[i] == type)
                return units[i] > 0;
        return false;
    }

    void displayInventory() const {
        cout << "\nBlood bank units:\n";
        for (int i = 0; i < MAX_BLOOD_TYPES; ++i)
            cout << "  " << types[i] << ": " << units[i] << '\n';
    }
};

// -------------------- Simple demonstration helpers --------------------

string chooseDepartment(const string& symptoms) {
    // Demonstration only: replace with approved clinical workflows.
    if (symptoms.find("chest") != string::npos ||
        symptoms.find("heart") != string::npos)
        return "Cardiology";
    if (symptoms.find("breath") != string::npos ||
        symptoms.find("lung") != string::npos)
        return "Emergency";
    return "Emergency";
}

int main() {
    Graph graph;
    for (int i = 0; i < 6; ++i)
        graph.addVertex();

    // Nodes: 0,1,2 are outdoor/demo locations; 3 is gate;
    // 4 and 5 are indoor departments.
    graph.addEdge(0, 1, 4);
    graph.addEdge(1, 3, 3);
    graph.addEdge(0, 2, 2);
    graph.addEdge(2, 3, 8);
    graph.addEdge(3, 4, 2);
    graph.addEdge(3, 5, 5);

    HashTable rooms;
    rooms.insertResource({"Cardiology", "CCU", 204, true});
    rooms.insertResource({"Emergency", "Emergency", 101, true});
    rooms.insertResource({"Emergency", "General with Oxygen", 102, false});

    BloodBank bloodBank;
    bloodBank.setStock("A+", 5);
    bloodBank.setStock("O-", 2);
    bloodBank.setStock("B+", 1);

    MaxHeap triage;

    cout << "Emergency Medical Dispatch Demo\n";
    rooms.displayInventory();
    bloodBank.displayInventory();

    int nextId = 1;
    char again = 'y';

    while (again == 'y' || again == 'Y') {
        Patient patient;
        patient.id = nextId++;

        cout << "\nPatient name: ";
        getline(cin, patient.name);

        cout << "Symptoms: ";
        getline(cin, patient.symptoms);

        cout << "Blood group (A+, A-, B+, B-, AB+, AB-, O+, O-): ";
        getline(cin, patient.bloodGroup);

        cout << "Location node (0-2): ";
        cin >> patient.locationNode;

        cout << "Severity (1-100): ";
        cin >> patient.severity;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (patient.locationNode < 0 || patient.locationNode > 2 ||
            patient.severity < 1 || patient.severity > 100) {
            cout << "Invalid location or severity; patient not added.\n";
        } else {
            string department = chooseDepartment(patient.symptoms);
            HospitalRoom* room = rooms.findAvailableRoom(department);

            if (room == NULL) {
                cout << "No free room in " << department
                     << "; patient not queued.\n";
            } else {
                cout << "Assigned " << department << ", room "
                     << room->roomNumber << " (" << room->bedType << ").\n";

                if (bloodBank.hasStock(patient.bloodGroup))
                    cout << "Blood group is in stock.\n";
                else
                    cout << "Blood group is out of stock or unrecognized.\n";

                if (triage.insert(patient)) {
                    rooms.updateAvailability(room->roomNumber, false);
                    cout << "Patient added to triage heap.\n";
                }
            }
        }

        cout << "Enter another patient? (y/n): ";
        cin >> again;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    triage.display();

    Patient dispatched;
    if (triage.extractMax(dispatched)) {
        cout << "\nDispatching highest-priority patient: "
             << dispatched.name << " (severity "
             << dispatched.severity << ").\n";

        string department = chooseDepartment(dispatched.symptoms);
        // In this demo the previously assigned first free room is represented
        // by the matching department room in the inventory.
        HospitalRoom* room = rooms.findAvailableRoom(department);

        // The room may now be marked occupied. Find the demo's room destination
        // by department explicitly.
        int roomNode = (department == "Cardiology") ? 4 : 5;
        int distance;
        string path;

        if (graph.dijkstraShortestPath(dispatched.locationNode, 3,
                                       distance, path))
            cout << "Outdoor route to hospital gate: " << path
                 << " (distance " << distance << ").\n";
        else
            cout << "Outdoor route unavailable.\n";

        if (graph.dijkstraShortestPath(3, roomNode, distance, path))
            cout << "Indoor route from gate to " << department
                 << " room: " << path << " (distance "
                 << distance << ").\n";
        else
            cout << "Indoor route unavailable.\n";

        (void)room;
    }

    // Edge-case demonstration: extracting from an empty heap.
    while (triage.extractMax(dispatched)) {
        // Drain remaining patients.
    }

    return 0;
}

