<<<<<<< HEAD
// patient.h - patient record
=======
// ============================================================================
//  Patient.h  -  Patient record stored in the Max-Heap triage queue
// ============================================================================
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
#ifndef PATIENT_H
#define PATIENT_H

#include "Common.h"

<<<<<<< HEAD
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

=======
class Patient {
public:
    int         id;             // unique patient id
    std::string name;
    std::string symptoms;       // free-text problem description
    int         bloodGroup;     // index 0..7  (see bloodName)
    int         severity;       // 1..100 (100 = most critical)
    int         houseNode;      // patient's house vertex in the city graph
    long        arrivalSeq;     // arrival order (tie-breaker: earlier call first)

    // ---- filled by the symptom -> department mapper
    std::string department;     // required department
    int         bedType;        // required bed type

    // ---- filled by the resource matcher
    int         hospitalIdx;    // -1 = no bed secured yet (waitlisted)
    std::string hospitalName;
    int         roomNumber;     // assigned room (0 = none)
    int         allocatedBed;   // bed type actually reserved (-1 = none)
    int         donorGroup;     // blood group of the unit reserved (-1 = none)

    Patient()
        : id(-1), bloodGroup(-1), severity(0), houseNode(-1), arrivalSeq(0),
          bedType(BED_EMERGENCY), hospitalIdx(-1), roomNumber(0),
          allocatedBed(-1), donorGroup(-1) {}

    // One-line summary used by the queue display.
    void printRow() const {
        std::cout << "  #" << id << "  " << std::left << std::setw(16) << name
                  << " Sev:" << std::right << std::setw(3) << severity
                  << "  Blood:" << std::left << std::setw(4) << bloodName(bloodGroup)
                  << " Dept:" << std::setw(17) << department << std::right;
        if (hospitalIdx >= 0)
            std::cout << " -> " << hospitalName << ", Room " << roomNumber;
        else
            std::cout << " -> [NO BED YET / WAITLISTED]";
        std::cout << "\n";
    }
};

>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
#endif
