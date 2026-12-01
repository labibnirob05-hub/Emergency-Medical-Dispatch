// patient.h - patient record
#ifndef PATIENT_H
#define PATIENT_H

#include "Common.h"

struct Patient
{
    int id;                // unique patient id
    char name[50];
    char symptoms[200];    // problem description
    int bloodGroup;        // 0..7 (see bloodNames)
    int severity;          // 1..100 (100 = most critical)
    int houseNode;         // patient's house in the city graph
    int arrivalSeq;        // arrival order (earlier call wins a tie)

    // filled by the symptom -> department step
    char department[32];
    int bedType;

    // filled by the bed / blood step
    int hospitalIdx;       // -1 = no bed yet (waitlisted)
    char hospitalName[64];
    int roomNumber;        // 0 = none
    int allocatedBed;      // bed type really reserved (-1 = none)
    int donorGroup;        // blood group reserved (-1 = none)
};

// gives every field a safe starting value
void initPatient(Patient &p)
{
    p.id = -1;
    p.name[0] = '\0';
    p.symptoms[0] = '\0';
    p.bloodGroup = -1;
    p.severity = 0;
    p.houseNode = -1;
    p.arrivalSeq = 0;
    p.department[0] = '\0';
    p.bedType = BED_EMERGENCY;
    p.hospitalIdx = -1;
    p.hospitalName[0] = '\0';
    p.roomNumber = 0;
    p.allocatedBed = -1;
    p.donorGroup = -1;
}

// one line summary used by the console queue display
void printPatientRow(const Patient &p)
{
    printf("  #%d  %-16s Sev:%3d  Blood:%-4s Dept:%-17s",
           p.id, p.name, p.severity, bloodName(p.bloodGroup), p.department);

    if (p.hospitalIdx >= 0)
        printf(" -> %s, Room %d\n", p.hospitalName, p.roomNumber);
    else
        printf(" -> [NO BED YET / WAITLISTED]\n");
}

#endif
