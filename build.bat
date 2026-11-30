@echo off
REM Builds the desktop app (needs MinGW-w64 g++ on PATH - the same one you used for main.exe)
"C:\Program Files\CodeBlocks\MinGW\bin\g++.exe" -std=c++11 -O2 -Wall -mwindows -static gui_main.cpp -o EmergencyDesk.exe -lcomctl32
if errorlevel 1 (echo BUILD FAILED) else (echo Built EmergencyDesk.exe - double-click it to run)
pause
