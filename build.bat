@echo off
<<<<<<< HEAD
REM Builds the STL-free desktop app (needs MinGW-w64 g++ on PATH)
g++ -O2 -Wall -mwindows -static gui_main.cpp -o EmergencyDesk.exe -lcomctl32 -lgdi32
=======
REM Builds the desktop app (needs MinGW-w64 g++ on PATH - the same one you used for main.exe)
"C:\Program Files\CodeBlocks\MinGW\bin\g++.exe" -std=c++11 -O2 -Wall -mwindows -static gui_main.cpp -o EmergencyDesk.exe -lcomctl32
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
if errorlevel 1 (echo BUILD FAILED) else (echo Built EmergencyDesk.exe - double-click it to run)
pause
