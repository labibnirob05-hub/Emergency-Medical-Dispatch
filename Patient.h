// ============================================================================
//  Patient.h  -  Patient record stored in the Max-Heap triage queue
// ============================================================================
#ifndef PATIENT_H
#define PATIENT_H

#include "Common.h"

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

#endif
