// ============================================================================
//  Ambulance.h  -  Ambulance unit stationed at a vertex of the city graph
// ============================================================================
#ifndef AMBULANCE_H
#define AMBULANCE_H

#include "Common.h"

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

#endif
