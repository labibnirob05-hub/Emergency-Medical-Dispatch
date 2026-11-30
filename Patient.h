#ifndef PATIENT_H
#define PATIENT_H

#include <string>
using namespace std;

// Basic record for one emergency patient.
class Patient {
public:
    int id;
    string name;
    string symptoms;
    string bloodGroup;
    int severity;       // 1 = least urgent, 100 = most urgent
    int locationNode;
    string department;
    string bedType;
    int roomNumber;

    Patient() {
        id = 0;
        severity = 1;
        locationNode = 0;
        roomNumber = -1;
    }
};

class Ambulance {
public:
    int id;
    int currentNode;
    bool available;

    Ambulance(int ambulanceId = 1, int node = 1) {
        id = ambulanceId;
        currentNode = node;
        available = true;
    }
};

class HospitalRoom {
public:
    int roomNumber;
    string department;
    string bedType;
    bool free;
    bool doctorAvailable;

    HospitalRoom(int room = 0, string dept = "", string type = "General",
                 bool isFree = true, bool doctor = true) {
        roomNumber = room;
        department = dept;
        bedType = type;
        free = isFree;
        doctorAvailable = doctor;
    }
};

#endif
