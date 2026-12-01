@echo off
REM Builds the STL-free desktop app (needs MinGW-w64 g++ on PATH)
g++ -O2 -Wall -mwindows -static gui_main.cpp -o EmergencyDesk.exe -lcomctl32 -lgdi32
if errorlevel 1 (echo BUILD FAILED) else (echo Built EmergencyDesk.exe - double-click it to run)
pause
