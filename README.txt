<<<<<<< HEAD
EMERGENCY MEDICAL DISPATCH - DESKTOP APP (ZERO STL VERSION)
===========================================================
Build : double-click build.bat   (or:  g++ -O2 -mwindows -static gui_main.cpp -o EmergencyDesk.exe -lcomctl32 -lgdi32)
Run   : EmergencyDesk.exe

WHAT CHANGED (ZERO STL):
  - Removed all C++ Standard Template Library headers (<vector>, <string>, <sstream>, <iostream>, <iomanip>).
  - Replaced std::string with fixed-size char[] buffers and custom copyStr() / snprintf() helpers.
  - Replaced std::vector in gui_main.cpp with fixed-size C arrays (HWND g_page[3][96], int g_houseNodes[64]).
  - Replaced std::ostringstream / std::cout redirection with direct buffer formatting and snprintf().
  - Added a live GDI visual City Map canvas in Admin Desk -> "City Map".

USER DESK (Patient tab)
  - Enter name, symptoms, blood group, location, how serious -> "Request Ambulance"
  - Check status / cancel a request using the Patient ID

ADMIN DESK (password: admin123 - change ADMIN_PASSWORD in gui_main.cpp)
  - Views: Triage Queue, Hospitals, Ambulances, Visual City Map, Symptom Rules
  - Actions: Dispatch most critical patient, update severity, cancel call,
             change free beds, add a room, change blood stock,
             mark ambulance mission complete, set/close roads

BEGINNER-STYLE CODE (same files, same features)
  - All .h and .cpp files were rewritten in simple beginner C++ (like the WinBGIm version):
    plain structs, fixed arrays, simple loops, no templates, no new/delete, no function pointers.
  - HashTable.h  : array + linear probing (text key -> number), no templates.
  - Graph.h      : adjacency matrix + simple Dijkstra (no linked lists, no custom min-heap).
  - MaxHeap.h    : array heap, patient search with a simple loop.
  - NOTE: EmergencyDesk.exe and gui_main.o are the OLD build. Double-click build.bat
          to compile the new code and create a fresh EmergencyDesk.exe.
=======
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
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
