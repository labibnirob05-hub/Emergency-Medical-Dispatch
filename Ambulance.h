<<<<<<< HEAD
// ambulance.h - ambulance record
=======
// ============================================================================
//  Ambulance.h  -  Ambulance unit stationed at a vertex of the city graph
// ============================================================================
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
#ifndef AMBULANCE_H
#define AMBULANCE_H

#include "Common.h"

<<<<<<< HEAD
struct Ambulance
{
    int id;
    char name[30];
    int stationNode;     // city graph node where the ambulance is parked
    bool available;
    int patientId;       // patient being served (-1 = none)
};

void initAmbulance(Ambulance &a, int id, const char name[], int station)
{
    a.id = id;
    copyStr(a.name, name, 30);
    a.stationNode = station;
    a.available = true;
    a.patientId = -1;
}

=======
class Ambulance {
public:
    int         id;
    std::string name;
    int         stationNode;   // city-graph vertex where the ambulance is parked
    bool        available;
    int         patientId;     // patient being served (-1 if idle)

    Ambulance() : id(0), stationNode(-1), available(true), patientId(-1) {}
    Ambulance(int i, const std::string& n, int station)
        : id(i), name(n), stationNode(station), available(true), patientId(-1) {}
};

>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
#endif
