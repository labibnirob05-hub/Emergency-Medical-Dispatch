EMERGENCY MEDICAL DISPATCH - DESKTOP APP
========================================
Build : double-click build.bat   (or:  g++ -std=c++11 -O2 -mwindows -static gui_main.cpp -o EmergencyDesk.exe -lcomctl32)
Run   : EmergencyDesk.exe

USER DESK (Patient tab)
  - Enter name, symptoms, blood group, location, how serious -> "Request Ambulance"
  - Gets a Patient ID, department, hospital, room, blood reservation
  - Check status / cancel a request using the Patient ID

ADMIN DESK (password: admin123 - change ADMIN_PASSWORD in gui_main.cpp)
  - Views: triage queue, hospitals+beds+blood, ambulances, city map, symptom rules
  - Actions: dispatch most critical patient, update severity, cancel call,
             change free beds, add a room, change blood stock,
             mark ambulance mission complete, set/close roads

Files: original headers (MaxHeap, Graph, HashTable, Hospital, EmergencySystem, ...) are reused.
EmergencySystem.h only gained small read-only accessor functions at the end of the class.
main.cpp (console version) still builds as before.
