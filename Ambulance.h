// ambulance.h - ambulance record
#ifndef AMBULANCE_H
#define AMBULANCE_H

#include "Common.h"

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

#endif
