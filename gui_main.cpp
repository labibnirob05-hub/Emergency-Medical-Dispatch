<<<<<<< HEAD
// gui_main.cpp - Windows GUI (Win32), no STL
// build: g++ -O2 -Wall -mwindows -static gui_main.cpp -o EmergencyDesk.exe -lcomctl32 -lgdi32
=======
// ============================================================================
//  gui_main.cpp  -  Desktop front end (Windows / Win32) for the
//  Emergency Medical Dispatch, Triage and Hospital Resource Management System
//
//  Two desks, one window:
//     PATIENT DESK : request an ambulance, check status, cancel a request
//     ADMIN DESK   : (password protected) dispatch, triage queue, beds, rooms,
//                    blood bank, ambulances and the city road network
//
//  It re-uses the original data structures unchanged
//  (MaxHeap, Graph + Dijkstra, HashTable) through EmergencySystem.
//
//  Build : see build.bat      g++ -std=c++11 -O2 -mwindows -static gui_main.cpp
//                                 -o EmergencyDesk.exe -lcomctl32
// ============================================================================
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
<<<<<<< HEAD
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "EmergencySystem.h"

const char *ADMIN_PASSWORD = "admin123";

EmergencySystem sys;                 // the whole dispatch system

HWND mainWindow = NULL;
HWND tabControl = NULL;
HFONT normalFont = NULL;
HFONT monoFont = NULL;

const int MAX_PAGE_CONTROLS = 96;
HWND pageControls[3][MAX_PAGE_CONTROLS];
int pageCount[3] = {0, 0, 0};
bool adminLoggedIn = false;

int houseNodes[64];                  // combo box position -> city node number
int houseNodeCount = 0;
int activeView = 0;                  // 0=Queue 1=Hospitals 2=Ambulances 3=Map 4=Rules

struct DispatchLog
{
    int patientId;
    char report[2048];
};
DispatchLog dispatched[64];
int dispatchedCount = 0;

// routes drawn on the map after a dispatch
int route1Nodes[MAX_VERTICES];       // ambulance -> patient (green)
int route1Len = 0;
int route2Nodes[MAX_VERTICES];       // patient -> hospital (red)
int route2Len = 0;
char routeBanner[128] = "";

char adminReport[16384];             // text shown in the admin text box

const char *DEPTS[6] = {"Trauma", "General Medicine", "Pulmonology", "Cardiology", "Neurology", "Critical Care"};
const int DEPT_COUNT = 6;
const int SEVERITY_LEVELS[4] = {25, 50, 75, 95};

int nodeX[20] = {115, 210, 340, 195, 295, 415,  55, 340, 285, 115,
                 455, 410, 465, 355, 415,  55, 245, 345,  75, 195};
int nodeY[20] = {235, 165, 175, 315, 275, 255, 195, 105, 355, 350,
                 190, 120, 310, 345, 395, 290,  85, 420, 445, 395};

// control ids (every button / box has its own number)
enum
{
    ID_TAB = 100,
    P_NAME, P_SYMPTOMS, P_BLOOD, P_HOUSE, P_COND, P_SUBMIT, P_PID, P_STATUS, P_CANCEL, P_RESULT, P_CANVAS,
    L_PASS, L_LOGIN,
    A_QUEUE, A_HOSP, A_AMB, A_MAP, A_SYM, A_LOG, A_CANVAS, A_LOGOUT,
=======
#include <sstream>
#include <vector>
#include <cstdlib>
#include <cstring>
#include "EmergencySystem.h"

// Change this password before handing the program to anybody.
static const char* ADMIN_PASSWORD = "admin123";

// ------------------------------------------------------------------ globals
static EmergencySystem* g_sys = nullptr;
static HWND  g_main = nullptr, g_tab = nullptr;
static HFONT g_font = nullptr, g_mono = nullptr;
static std::vector<HWND> g_page[3];        // 0 = patient, 1 = admin login, 2 = admin panel
static bool  g_admin = false;
static std::vector<int> g_houseNodes;      // combo index -> city-graph node id

static const char* DEPTS[] = { "Trauma", "General Medicine", "Pulmonology", "Cardiology", "Neurology", "Critical Care" };
static const int   DEPT_COUNT = 6;
static const int   SEVERITY_LEVELS[] = { 25, 50, 75, 95 };

enum {
    ID_TAB = 100,
    P_NAME, P_SYMPTOMS, P_BLOOD, P_HOUSE, P_COND, P_SUBMIT, P_PID, P_STATUS, P_CANCEL, P_RESULT,
    L_PASS, L_LOGIN,
    A_QUEUE, A_HOSP, A_AMB, A_MAP, A_SYM, A_LOG, A_LOGOUT,
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
    A_DISPATCH, A_SEV_ID, A_SEV_VAL, A_SEV_BTN, A_CANCEL,
    B_HOSP, B_ROOM, B_DELTA, B_APPLY,
    R_HOSP, R_NUM, R_DEPT, R_BED, R_TOTAL, R_FREE, R_ADD,
    K_HOSP, K_GROUP, K_DELTA, K_APPLY,
    M_AMB, M_DONE,
    G_A, G_B, G_LEN, G_SET, G_CLOSE
};

<<<<<<< HEAD
// gets a control (button, edit box ...) from its id
HWND getControl(int id)
{
    return GetDlgItem(mainWindow, id);
}

// reads the text of a control into 'out'
void getText(int id, char out[], int maxLength)
{
    HWND control = getControl(id);
    if (control == NULL)
    {
        out[0] = '\0';
        return;
    }
    GetWindowTextA(control, out, maxLength);
}

// removes spaces at the start and at the end of a text
void trimText(char text[])
{
    int start = 0;
    int end = (int)strlen(text);

    while (start < end && isspace((unsigned char)text[start]))
        start++;
    while (end > start && isspace((unsigned char)text[end - 1]))
        end--;

    int n = end - start;
    for (int i = 0; i < n; i++)
        text[i] = text[start + i];
    text[n] = '\0';
}

void warn(const char message[])
{
    MessageBoxA(mainWindow, message, "Please check", MB_OK | MB_ICONWARNING);
}

bool getInt(int id, const char what[], int &value)
{
    char text[64];
    getText(id, text, 64);
    trimText(text);

    char *end;
    long number = strtol(text, &end, 10);
    if (text[0] == '\0' || *end != '\0')
    {
        char message[128];
        sprintf(message, "Please enter a whole number for: %s", what);
        warn(message);
        return false;
    }
    value = (int)number;
    return true;
}

// which item is selected in a combo box (-1 = none)
int comboSelected(int id)
{
    return (int)SendMessageA(getControl(id), CB_GETCURSEL, 0, 0);
}

void addComboItem(int id, const char text[])
{
    SendMessageA(getControl(id), CB_ADDSTRING, 0, (LPARAM)text);
}

void selectComboItem(int id, int index)
{
    SendMessageA(getControl(id), CB_SETCURSEL, (WPARAM)index, 0);
}

// creates one control and remembers it in its page
HWND makeControl(int page, const char className[], const char text[], DWORD style,
                 int x, int y, int w, int h, int id = 0)
{
    DWORD extraStyle = 0;
    if (strcmp(className, "EDIT") == 0)
        extraStyle = WS_EX_CLIENTEDGE;

    HWND control = CreateWindowExA(extraStyle, className, text, WS_CHILD | WS_VISIBLE | style,
                                   x, y, w, h, mainWindow, (HMENU)(INT_PTR)id,
                                   GetModuleHandleA(NULL), NULL);
    SendMessageA(control, WM_SETFONT, (WPARAM)normalFont, TRUE);

    if (page >= 0 && page < 3 && pageCount[page] < MAX_PAGE_CONTROLS)
    {
        pageControls[page][pageCount[page]] = control;
        pageCount[page]++;
    }
    return control;
}

HWND makeLabel(int page, const char text[], int x, int y, int w)
{
    return makeControl(page, "STATIC", text, SS_LEFT, x, y, w, 20);
}

HWND makeEdit(int page, int id, int x, int y, int w)
{
    return makeControl(page, "EDIT", "", ES_AUTOHSCROLL | WS_TABSTOP, x, y, w, 24, id);
}

HWND makeButton(int page, const char text[], int id, int x, int y, int w, int h = 28)
{
    return makeControl(page, "BUTTON", text, BS_PUSHBUTTON | WS_TABSTOP, x, y, w, h, id);
}

HWND makeCombo(int page, int id, int x, int y, int w)
{
    return makeControl(page, "COMBOBOX", "", CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP, x, y, w, 220, id);
}

HWND makeGroup(int page, const char text[], int x, int y, int w, int h)
{
    return makeControl(page, "BUTTON", text, BS_GROUPBOX, x, y, w, h);
}

// A big read-only text box (monospace font)
HWND makeLogBox(int page, int id, int x, int y, int w, int h)
{
    HWND box = makeControl(page, "EDIT", "",
                           ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | ES_AUTOHSCROLL | WS_VSCROLL | WS_HSCROLL,
                           x, y, w, h, id);
    SendMessageA(box, WM_SETFONT, (WPARAM)monoFont, TRUE);
    SendMessageA(box, EM_SETLIMITTEXT, 2000000, 0);
    return box;
}

// shows the controls of the right page and hides all the others
void showPage()
{
    int tab = TabCtrl_GetCurSel(tabControl);
    int active;
    if (tab == 0)
        active = 0;
    else if (adminLoggedIn)
        active = 2;
    else
        active = 1;

    for (int p = 0; p < 3; p++)
    {
        for (int i = 0; i < pageCount[p]; i++)
        {
            if (p == active)
                ShowWindow(pageControls[p][i], SW_SHOW);
            else
                ShowWindow(pageControls[p][i], SW_HIDE);
        }
    }

    if (active == 2 && activeView == 3)
    {
        ShowWindow(getControl(A_LOG), SW_HIDE);
        ShowWindow(getControl(A_CANVAS), SW_SHOW);
    }
    else
    {
        ShowWindow(getControl(A_CANVAS), SW_HIDE);
        if (active == 2)
            ShowWindow(getControl(A_LOG), SW_SHOW);
    }
    InvalidateRect(mainWindow, NULL, TRUE);
}

// refills the ambulance combo box (Admin -> Ambulance fleet)
void refreshAmbulanceCombo()
{
    int keep = comboSelected(M_AMB);

    SendMessageA(getControl(M_AMB), CB_RESETCONTENT, 0, 0);
    for (int i = 0; i < sys.fleetCount; i++)
    {
        Ambulance &a = sys.fleet[i];
        char item[128];
        if (a.available)
            sprintf(item, "%d. %s - AVAILABLE", a.id, a.name);
        else
            sprintf(item, "%d. %s - BUSY (patient #%d)", a.id, a.name, a.patientId);
        addComboItem(M_AMB, item);
    }
    if (keep < 0 || keep >= sys.fleetCount)
        keep = 0;
    if (sys.fleetCount > 0)
        selectComboItem(M_AMB, keep);
}

void makeQueueReport(char out[], int outSize)
{
    int n = sys.queueSize();
    int pos = snprintf(out, outSize,
                       "======================================================================\r\n"
                       "  TRIAGE QUEUE (Max-Heap, highest severity first)  [Size: %d/%d]\r\n"
                       "======================================================================\r\n",
                       n, sys.queueCapacity());

    if (n == 0)
    {
        snprintf(out + pos, outSize - pos, "  (Triage queue is currently empty)\r\n");
        return;
    }

    Patient list[MAX_PATIENTS];
    int got = sys.getSortedQueue(list, MAX_PATIENTS);

    for (int i = 0; i < got && pos + 200 < outSize; i++)
    {
        Patient &p = list[i];
        if (p.hospitalIdx >= 0)
            pos += snprintf(out + pos, outSize - pos,
                            " %2d. #%d  %-15s Sev:%3d  Blood:%-3s Dept:%-16s -> %s (Room %d)\r\n",
                            i + 1, p.id, p.name, p.severity, bloodName(p.bloodGroup),
                            p.department, p.hospitalName, p.roomNumber);
        else
            pos += snprintf(out + pos, outSize - pos,
                            " %2d. #%d  %-15s Sev:%3d  Blood:%-3s Dept:%-16s -> [WAITLISTED - NO BED]\r\n",
                            i + 1, p.id, p.name, p.severity, bloodName(p.bloodGroup), p.department);
    }
}

void makeHospitalsReport(char out[], int outSize)
{
    int pos = snprintf(out, outSize,
                       "======================================================================\r\n"
                       "  HOSPITAL RESOURCES & BLOOD BANK (Hash Tables)\r\n"
                       "======================================================================\r\n");

    for (int h = 0; h < sys.hospCount; h++)
    {
        Hospital &H = sys.hospitals[h];

        pos += snprintf(out + pos, outSize - pos,
                        "\r\n  %s - %s  (City Gate Node %d)\r\n"
                        "  ------------------------------------------------------------------\r\n",
                        H.id, H.name, H.cityGateNode);

        // sort the rooms by room number (insertion sort on positions)
        int order[MAX_ROOMS];
        for (int i = 0; i < H.roomCount; i++)
            order[i] = i;
        for (int i = 1; i < H.roomCount; i++)
        {
            int key = order[i];
            int j = i - 1;
            while (j >= 0 && H.rooms[order[j]].roomNumber > H.rooms[key].roomNumber)
            {
                order[j + 1] = order[j];
                j--;
            }
            order[j + 1] = key;
        }

        for (int i = 0; i < H.roomCount && pos + 128 < outSize; i++)
        {
            Room &r = H.rooms[order[i]];
            pos += snprintf(out + pos, outSize - pos,
                            "  Room %d  %-17s %-18s Free Beds: %d/%d%s\r\n",
                            r.roomNumber, r.department, bedTypeName(r.bedType),
                            r.freeBeds, r.totalBeds, (r.freeBeds == 0 ? "  [FULL]" : ""));
        }

        pos += snprintf(out + pos, outSize - pos, "  Blood Bank: ");
        for (int g = 0; g < BLOOD_GROUP_COUNT; g++)
        {
            pos += snprintf(out + pos, outSize - pos, "%s=%d%s", bloodName(g), H.bloodUnits(g),
                            (g < BLOOD_GROUP_COUNT - 1 ? "  " : "\r\n"));
        }
    }
}

void makeAmbulancesReport(char out[], int outSize)
{
    int pos = snprintf(out, outSize,
                       "======================================================================\r\n"
                       "  AMBULANCE FLEET STATUS\r\n"
                       "======================================================================\r\n");

    for (int i = 0; i < sys.fleetCount; i++)
    {
        Ambulance &a = sys.fleet[i];
        if (a.available)
            pos += snprintf(out + pos, outSize - pos,
                            "  %d. %-14s Station: %-32s [AVAILABLE]\r\n",
                            a.id, a.name, sys.city.getName(a.stationNode));
        else
            pos += snprintf(out + pos, outSize - pos,
                            "  %d. %-14s Station: %-32s [BUSY - Serving Patient #%d]\r\n",
                            a.id, a.name, sys.city.getName(a.stationNode), a.patientId);
    }
}

void makeRulesReport(char out[], int outSize)
{
    int pos = snprintf(out, outSize,
                       "======================================================================\r\n"
                       "  SYMPTOM -> DEPARTMENT RULES (Hash Table: %d entries)\r\n"
                       "======================================================================\r\n",
                       sys.ruleTableSize());

    for (int i = 0; i < sys.ruleCount && pos + 128 < outSize; i++)
    {
        SymptomRule &r = sys.rules[i];
        pos += snprintf(out + pos, outSize - pos,
                        "  %-14s -> %-18s %-18s (Priority %d)\r\n",
                        r.keyword, r.department, bedTypeName(r.bedType), r.priority);
    }
}

void switchAdminView(int view)
{
    activeView = view;

    if (view == 3)
    {
        ShowWindow(getControl(A_LOG), SW_HIDE);
        ShowWindow(getControl(A_CANVAS), SW_SHOW);
        InvalidateRect(getControl(A_CANVAS), NULL, TRUE);
        return;
    }

    ShowWindow(getControl(A_CANVAS), SW_HIDE);
    ShowWindow(getControl(A_LOG), SW_SHOW);

    adminReport[0] = '\0';
    if (view == 0)
        makeQueueReport(adminReport, 16384);
    else if (view == 1)
        makeHospitalsReport(adminReport, 16384);
    else if (view == 2)
    {
        refreshAmbulanceCombo();
        makeAmbulancesReport(adminReport, 16384);
    }
    else if (view == 4)
        makeRulesReport(adminReport, 16384);

    SetWindowTextA(getControl(A_LOG), adminReport);
}

void showAdminMessage(const char text[])
{
    activeView = -1;
    ShowWindow(getControl(A_CANVAS), SW_HIDE);
    ShowWindow(getControl(A_LOG), SW_SHOW);
    SetWindowTextA(getControl(A_LOG), text);
    refreshAmbulanceCombo();
}

//  PATIENT DESK

void saveDispatchReport(int patientId, const char text[])
{
    for (int i = 0; i < dispatchedCount; i++)
    {
        if (dispatched[i].patientId == patientId)
        {
            copyStr(dispatched[i].report, text, 2048);
            return;
        }
    }
    if (dispatchedCount < 64)
    {
        dispatched[dispatchedCount].patientId = patientId;
        copyStr(dispatched[dispatchedCount].report, text, 2048);
        dispatchedCount++;
    }
}

// returns the saved report of a dispatched patient, or NULL
const char *findDispatchReport(int patientId)
{
    for (int i = 0; i < dispatchedCount; i++)
        if (dispatched[i].patientId == patientId)
            return dispatched[i].report;
    return NULL;
}

void makePatientStatus(int id, char out[], int outSize)
{
    Patient p;

    if (sys.findQueuedPatient(id, p))
    {
        int dist[MAX_VERTICES];
        int parent[MAX_VERTICES];
        int bestAmb = -1;

        sys.city.dijkstraAll(p.houseNode, dist, parent);

        // nearest AVAILABLE ambulance
        for (int i = 0; i < sys.fleetCount; i++)
        {
            if (!sys.fleet[i].available)
                continue;
            int d = dist[sys.fleet[i].stationNode];
            if (d < INF_DIST && (bestAmb < 0 || d < dist[sys.fleet[bestAmb].stationNode]))
                bestAmb = i;
        }
        // if all are busy, show the nearest station anyway
        if (bestAmb < 0)
        {
            for (int i = 0; i < sys.fleetCount; i++)
            {
                int d = dist[sys.fleet[i].stationNode];
                if (d < INF_DIST && (bestAmb < 0 || d < dist[sys.fleet[bestAmb].stationNode]))
                    bestAmb = i;
            }
        }

        char ambulanceLine[256];
        if (bestAmb >= 0)
        {
            Ambulance &a = sys.fleet[bestAmb];
            sprintf(ambulanceLine, "%s stands at %s (%s)", a.name,
                    sys.city.getName(a.stationNode),
                    a.available ? "AVAILABLE" : "BUSY - will dispatch next");
        }
        else
            strcpy(ambulanceLine, "No reachable ambulance station from your location");

        char hospitalPart[1536];
        if (p.hospitalIdx >= 0)
        {
            Hospital &H = sys.hospitals[p.hospitalIdx];
            PathResult roadPath;
            PathResult indoorPath;
            char roadText[512];
            char indoorText[512];

            clearPath(roadPath);
            clearPath(indoorPath);

            sys.city.dijkstraShortestPath(p.houseNode, H.cityGateNode, roadPath);
            sys.city.formatPath(roadPath, roadText, 512);
            H.indoorRoute(p.roomNumber, indoorPath);
            H.indoor.formatPath(indoorPath, indoorText, 512);

            char bloodText[96];
            if (p.donorGroup >= 0)
                strcpy(bloodText, bloodName(p.donorGroup));
            else
                strcpy(bloodText, "Out of stock at hospital (transfer arranged)");

            snprintf(hospitalPart, sizeof(hospitalPart),
                     "Your request is accepted by Destination: %s (%s).\r\n"
                     "An ambulance (%s).\r\n\r\n"
                     "Assigned Room : Room %d (%s - %s bed reserved)\r\n"
                     "Blood Unit    : %s\r\n\r\n"
                     "Shortest Path (Patient -> Hospital): %d m (~%d min)\r\n"
                     "  %s\r\n\r\n"
                     "Shortest Path (Hospital -> Room %d): %d m\r\n"
                     "  %s\r\n",
                     H.name, H.id,
                     ambulanceLine,
                     p.roomNumber, p.department, bedTypeName(p.allocatedBed),
                     bloodText,
                     roadPath.distance, etaMinutes(roadPath.distance), roadText,
                     p.roomNumber, indoorPath.distance, indoorText);
        }
        else
        {
            snprintf(hospitalPart, sizeof(hospitalPart),
                     "Destination   : No suitable bed free right now (Waitlisted)\r\n"
                     "Ambulance     : %s\r\n",
                     ambulanceLine);
        }

        snprintf(out, outSize,
                 "%s\r\n"
                 "--------------------------------------------------\r\n"
                 "Patient ID    : #%d (%s)\r\n"
                 "Your Location : %s\r\n"
                 "Blood Group   : %s   |   Severity: %d/100\r\n"
                 "Queue Position: %d patient(s) waiting (most critical dispatched first)",
                 hospitalPart,
                 p.id, p.name,
                 sys.city.getName(p.houseNode),
                 bloodName(p.bloodGroup), p.severity,
                 sys.queueSize());
        return;
    }

    const char *saved = findDispatchReport(id);
    if (saved != NULL)
    {
        copyStr(out, saved, outSize);
        return;
    }

    for (int i = 0; i < sys.fleetCount; i++)
    {
        Ambulance &a = sys.fleet[i];
        if (!a.available && a.patientId == id)
        {
            snprintf(out, outSize,
                     "Request status : AMBULANCE DISPATCHED\r\n\r\n"
                     "%s (from %s) is on its way to you (Patient #%d).\r\n"
                     "Please stay where you are and keep your phone close.",
                     a.name, sys.city.getName(a.stationNode), id);
            return;
        }
    }

    snprintf(out, outSize,
             "No active request found for ID #%d.\r\n\r\n"
             "It may already be completed, cancelled, or the ID is wrong.", id);
}

// button: "Request Ambulance"
void onPatientSubmit()
{
    char name[50];
    char symptoms[200];

    getText(P_NAME, name, 50);
    getText(P_SYMPTOMS, symptoms, 200);
    trimText(name);
    trimText(symptoms);

    if (name[0] == '\0' || symptoms[0] == '\0')
    {
        warn("Please enter the patient's name and the symptoms.");
        return;
    }

    int bloodChoice = comboSelected(P_BLOOD);
    int houseChoice = comboSelected(P_HOUSE);
    int condChoice = comboSelected(P_COND);
    if (bloodChoice < 0 || houseChoice < 0 || condChoice < 0)
    {
        warn("Please choose blood group, location and how serious it is.");
        return;
    }

    char err[128];
    err[0] = '\0';
    int id = sys.registerEmergency(name, symptoms, bloodChoice, houseNodes[houseChoice],
                                   SEVERITY_LEVELS[condChoice], err);
    if (id < 0)
    {
        char message[256];
        sprintf(message, "Your request could NOT be registered:\r\n\r\n%s", err);
        SetWindowTextA(getControl(P_RESULT), message);
        return;
    }

    char status[1024];
    char full[1280];
    char idText[16];

    makePatientStatus(id, status, 1024);
    snprintf(full, sizeof(full),
             "YOUR REQUEST HAS BEEN REGISTERED.\r\n"
             "Please write down your Patient ID: #%d\r\n\r\n%s", id, status);
    SetWindowTextA(getControl(P_RESULT), full);

    sprintf(idText, "%d", id);
    SetWindowTextA(getControl(P_PID), idText);
    SetWindowTextA(getControl(P_NAME), "");
    SetWindowTextA(getControl(P_SYMPTOMS), "");
}

// button: "Check status"
void onPatientStatus()
{
    int id;
    char status[1024];

    if (!getInt(P_PID, "Patient ID", id))
        return;
    makePatientStatus(id, status, 1024);
    SetWindowTextA(getControl(P_RESULT), status);
}

// button: "Cancel request"
void onPatientCancel()
{
    int id;
    char message[256];

    if (!getInt(P_PID, "Patient ID", id))
        return;
    if (MessageBoxA(mainWindow, "Cancel this emergency request?", "Confirm", MB_YESNO | MB_ICONQUESTION) != IDYES)
        return;

    if (sys.cancelEmergency(id))
        sprintf(message, "Request #%d has been cancelled and the reserved bed/blood was released.", id);
    else
        sprintf(message, "Request #%d was not found in the waiting queue.\r\n(It may already have been dispatched.)", id);
    SetWindowTextA(getControl(P_RESULT), message);
}

//  ADMIN DESK

void onLogin()
{
    char password[64];
    getText(L_PASS, password, 64);

    if (strcmp(password, ADMIN_PASSWORD) == 0)
    {
        adminLoggedIn = true;
        SetWindowTextA(getControl(L_PASS), "");
        showPage();
        refreshAmbulanceCombo();
        switchAdminView(1);
    }
    else
    {
        MessageBoxA(mainWindow, "Incorrect admin password.", "Admin Desk", MB_OK | MB_ICONERROR);
    }
}

// copies a path (list of nodes) into a route array for the map
int copyRoute(PathResult &path, int route[])
{
    int n = 0;
    if (path.reachable)
    {
        for (int i = 0; i < path.length; i++)
        {
            route[i] = path.nodes[i];
            n++;
        }
    }
    return n;
}

// button: "Dispatch most critical patient"
void onDispatch()
{
    char summary[2048];

    if (sys.dispatchNext(summary, 2048))
    {
        int id = sys.lastPatientId;
        saveDispatchReport(id, summary);

        char shownId[32];
        getText(P_PID, shownId, 32);
        if (atoi(shownId) == id)
            SetWindowTextA(getControl(P_RESULT), summary);

        // remember the two routes for the map
        route1Len = copyRoute(sys.lastRoute1, route1Nodes);
        route2Len = copyRoute(sys.lastRoute2, route2Nodes);
        sprintf(routeBanner, "Active Route (#%d %s): Green=%s->Patient | Red=Patient->Hospital",
                id, sys.lastPatientName, sys.lastAmbulanceName);
    }
    showAdminMessage(summary);
}

// button: "Update severity"
void onUpdateSeverity()
{
    int id;
    int severity;
    char message[256];

    if (!getInt(A_SEV_ID, "Patient ID", id) || !getInt(A_SEV_VAL, "Severity", severity))
        return;

    if (sys.updateSeverity(id, severity))
        sprintf(message, "Updated Patient #%d severity to %d/100 (Max-Heap re-ordered).", id, severity);
    else
        sprintf(message, "Failed to update severity for Patient #%d (check ID and 1..100 range).", id);
    showAdminMessage(message);
}

// button: "Cancel this patient's call"
void onCancelCall()
{
    int id;
    char message[256];

    if (!getInt(A_SEV_ID, "Patient ID", id))
        return;

    if (sys.cancelEmergency(id))
        sprintf(message, "Cancelled Patient #%d and released reserved bed/blood.", id);
    else
        sprintf(message, "Patient #%d not found in waiting queue.", id);
    showAdminMessage(message);
}

// panel: "Bed availability"
void onBedApply()
{
    int room;
    int delta;
    int h = comboSelected(B_HOSP);
    char message[256];

    if (h < 0 || !getInt(B_ROOM, "Room number", room) || !getInt(B_DELTA, "Change in free beds", delta))
        return;

    Hospital &H = sys.hospitals[h];
    if (sys.updateBedAvailability(H.id, room, delta))
        sprintf(message, "Updated %s (%s), Room %d free beds by %s%d.",
                H.name, H.id, room, (delta > 0 ? "+" : ""), delta);
    else
        sprintf(message, "Failed to update Room %d at %s (room missing or bed count out of bounds).", room, H.id);
    showAdminMessage(message);
}

// panel: "Add a new room"
void onAddRoom()
{
    int room;
    int total;
    int freeBeds;
    int h = comboSelected(R_HOSP);
    int dept = comboSelected(R_DEPT);
    int bed = comboSelected(R_BED);
    char message[256];

    if (h < 0 || dept < 0 || bed < 0)
        return;
    if (!getInt(R_NUM, "Room number", room) || !getInt(R_TOTAL, "Total beds", total) ||
            !getInt(R_FREE, "Free beds", freeBeds))
        return;

    Hospital &H = sys.hospitals[h];
    if (H.addRoom(room, DEPTS[dept], bed, total, freeBeds))
        sprintf(message, "Added Room %d (%s, %s, %d/%d beds) to %s.",
                room, DEPTS[dept], bedTypeName(bed), freeBeds, total, H.name);
    else
        sprintf(message, "Failed to add Room %d to %s (duplicate room or invalid counts).", room, H.name);
    showAdminMessage(message);
}

// panel: "Blood bank"
void onBloodApply()
{
    int delta;
    int h = comboSelected(K_HOSP);
    int group = comboSelected(K_GROUP);
    char message[256];

    if (h < 0 || group < 0 || !getInt(K_DELTA, "Change in units", delta))
        return;

    Hospital &H = sys.hospitals[h];
    if (sys.updateBloodStock(H.id, group, delta))
        sprintf(message, "Updated %s %s blood stock by %s%d (now %d units).",
                H.name, bloodName(group), (delta > 0 ? "+" : ""), delta, H.bloodUnits(group));
    else
        sprintf(message, "Failed to update %s stock at %s (underflow rejected).", bloodName(group), H.id);
    showAdminMessage(message);
}

// panel: "Ambulance fleet" -> Mission complete
void onMissionDone()
{
    int pos = comboSelected(M_AMB);
    char message[256];

    if (pos < 0)
        return;

    Ambulance &a = sys.fleet[pos];
    if (sys.completeMission(a.id))
        sprintf(message, "%s marked AVAILABLE again.", a.name);
    else
        sprintf(message, "%s is already available.", a.name);
    showAdminMessage(message);
}

// panel: "City road network" (set road length / close road)
void onRoadChange(int buttonId)
{
    int a;
    int b;
    int length = 0;
    char message[256];

    if (!getInt(G_A, "Node A", a) || !getInt(G_B, "Node B", b))
        return;
    if (buttonId == G_SET && !getInt(G_LEN, "Length (m)", length))
        return;

    if (!sys.city.isValid(a) || !sys.city.isValid(b))
    {
        sprintf(message, "Node IDs must be between 0 and %d.", sys.city.vertexCount() - 1);
        warn(message);
        return;
    }

    if (buttonId == G_SET)
    {
        bool ok;
        if (sys.city.hasEdge(a, b))
            ok = sys.city.updateEdgeWeight(a, b, length);
        else
            ok = sys.city.addEdge(a, b, length);

        if (ok)
            sprintf(message, "Road between Node %d and Node %d set to %d m.", a, b, length);
        else
            sprintf(message, "Failed to set road between Node %d and Node %d.", a, b);
    }
    else
    {
        if (sys.city.removeEdge(a, b))
            sprintf(message, "Closed road between Node %d and Node %d.", a, b);
        else
            sprintf(message, "No direct road found between Node %d and Node %d.", a, b);
    }
    showAdminMessage(message);
}

// called when any button is clicked
void onCommand(int id)
{
    if (id == P_SUBMIT)
        onPatientSubmit();
    else if (id == P_STATUS)
        onPatientStatus();
    else if (id == P_CANCEL)
        onPatientCancel();
    else if (id == L_LOGIN)
        onLogin();
    else if (id == A_LOGOUT)
    {
        adminLoggedIn = false;
        showPage();
    }
    else if (id == A_QUEUE)
        switchAdminView(0);
    else if (id == A_HOSP)
        switchAdminView(1);
    else if (id == A_AMB)
        switchAdminView(2);
    else if (id == A_MAP)
        switchAdminView(3);
    else if (id == A_SYM)
        switchAdminView(4);
    else if (id == A_DISPATCH)
        onDispatch();
    else if (id == A_SEV_BTN)
        onUpdateSeverity();
    else if (id == A_CANCEL)
        onCancelCall();
    else if (id == B_APPLY)
        onBedApply();
    else if (id == R_ADD)
        onAddRoom();
    else if (id == K_APPLY)
        onBloodApply();
    else if (id == M_DONE)
        onMissionDone();
    else if (id == G_SET || id == G_CLOSE)
        onRoadChange(id);
}

//  DRAWING THE CITY MAP (GDI)

void drawRoute(HDC hdc, double scaleX, double scaleY, int route[], int count, COLORREF color, int shift)
{
    if (count < 2)
        return;

    HPEN pen = CreatePen(PS_SOLID, 3, color);
    HBRUSH brush = CreateSolidBrush(color);
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);

    for (int i = 0; i < count - 1; i++)
    {
        int u = route[i];
        int v = route[i + 1];
        if (u < 0 || u >= 20 || v < 0 || v >= 20)
            continue;

        double x1 = nodeX[u] * scaleX;
        double y1 = (nodeY[u] + 25) * scaleY;
        double x2 = nodeX[v] * scaleX;
        double y2 = (nodeY[v] + 25) * scaleY;

        double dx = x2 - x1;
        double dy = y2 - y1;
        double length = sqrt(dx * dx + dy * dy);
        if (length < 1.0)
            continue;

        x1 = x1 + (-dy / length) * shift;
        y1 = y1 + (dx / length) * shift;
        x2 = x2 + (-dy / length) * shift;
        y2 = y2 + (dx / length) * shift;

        MoveToEx(hdc, (int)x1, (int)y1, NULL);
        LineTo(hdc, (int)x2, (int)y2);

        // arrow head
        double ux = dx / length;
        double uy = dy / length;
        double tipX = x2 - ux * 12.0;
        double tipY = y2 - uy * 12.0;
        double baseX = tipX - ux * 9.0;
        double baseY = tipY - uy * 9.0;

        POINT arrow[3];
        arrow[0].x = (LONG)tipX;
        arrow[0].y = (LONG)tipY;
        arrow[1].x = (LONG)(baseX + (-uy) * 4.5);
        arrow[1].y = (LONG)(baseY + ux * 4.5);
        arrow[2].x = (LONG)(baseX - (-uy) * 4.5);
        arrow[2].y = (LONG)(baseY - ux * 4.5);
        Polygon(hdc, arrow, 3);
    }

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

// draws the whole city map: roads, routes (optional) and places
void drawCityMap(HDC hdc, int width, int height, bool showRoute)
{
    RECT box;
    box.left = 0;
    box.top = 0;
    box.right = width;
    box.bottom = height;

    HBRUSH background = CreateSolidBrush(RGB(246, 249, 252));
    FillRect(hdc, &box, background);
    DeleteObject(background);
    FrameRect(hdc, &box, (HBRUSH)GetStockObject(GRAY_BRUSH));

    SetBkMode(hdc, TRANSPARENT);
    HFONT oldFont = (HFONT)SelectObject(hdc, normalFont);

    double scaleX = width / 525.0;
    double scaleY = height / 560.0;

    const char *title = "RAJSHAHI CITY DISPATCH GRAPH (Red=Hospital, Green=Ambulance, Blue=House)";
    TextOutA(hdc, 10, 6, title, (int)strlen(title));

    int n = sys.city.vertexCount();
    if (n > 20)
        n = 20;

    HPEN roadPen = CreatePen(PS_SOLID, 2, RGB(170, 182, 196));
    HPEN oldPen = (HPEN)SelectObject(hdc, roadPen);

    for (int u = 0; u < n; u++)
    {
        for (int v = u + 1; v < n; v++)
        {
            int meters = sys.city.getRoad(u, v);
            if (meters <= 0)
                continue;

            int x1 = (int)(nodeX[u] * scaleX);
            int y1 = (int)((nodeY[u] + 25) * scaleY);
            int x2 = (int)(nodeX[v] * scaleX);
            int y2 = (int)((nodeY[v] + 25) * scaleY);
            MoveToEx(hdc, x1, y1, NULL);
            LineTo(hdc, x2, y2);

            if (width >= 450)
            {
                char text[16];
                sprintf(text, "%dm", meters);
                SetTextColor(hdc, RGB(95, 105, 120));
                TextOutA(hdc, (x1 + x2) / 2 - 12, (y1 + y2) / 2 - 7, text, (int)strlen(text));
            }
        }
    }
    SelectObject(hdc, oldPen);
    DeleteObject(roadPen);

    if (showRoute)
    {
        drawRoute(hdc, scaleX, scaleY, route1Nodes, route1Len, RGB(22, 163, 74), -3);
        drawRoute(hdc, scaleX, scaleY, route2Nodes, route2Len, RGB(220, 38, 38), +3);
        if (routeBanner[0] != '\0')
        {
            SetTextColor(hdc, RGB(180, 25, 35));
            TextOutA(hdc, 10, 22, routeBanner, (int)strlen(routeBanner));
        }
    }

    int radius = 8;
    if (width >= 450)
        radius = 11;

    for (int i = 0; i < n; i++)
    {
        int cx = (int)(nodeX[i] * scaleX);
        int cy = (int)((nodeY[i] + 25) * scaleY);
        int type = sys.city.getType(i);

        COLORREF color = RGB(120, 130, 145);              // junction = grey
        if (type == NT_HOSPITAL_GATE)
            color = RGB(215, 45, 55);                     // hospital = red
        else if (type == NT_AMBULANCE)
            color = RGB(25, 155, 75);                     // ambulance = green
        else if (type == NT_HOUSE)
            color = RGB(45, 115, 225);                    // house = blue

        HBRUSH circleBrush = CreateSolidBrush(color);
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, circleBrush);
        Ellipse(hdc, cx - radius, cy - radius, cx + radius, cy + radius);
        SelectObject(hdc, oldBrush);
        DeleteObject(circleBrush);

        char number[8];
        sprintf(number, "%d", i);
        SetTextColor(hdc, RGB(255, 255, 255));
        if (i >= 10)
            TextOutA(hdc, cx - 6, cy - 7, number, (int)strlen(number));
        else
            TextOutA(hdc, cx - 3, cy - 7, number, (int)strlen(number));

        // name under the circle (without the "House: " part)
        const char *fullName = sys.city.getName(i);
        const char *shortName = fullName;
        if (strncmp(fullName, "House: ", 7) == 0)
            shortName = fullName + 7;

        char label[20];
        if (width >= 450)
            copyStr(label, shortName, 16);
        else
            copyStr(label, shortName, 10);
        SetTextColor(hdc, RGB(25, 30, 40));
        TextOutA(hdc, cx - 22, cy + radius + 1, label, (int)strlen(label));
    }

    SelectObject(hdc, oldFont);
}

//  BUILDING THE WINDOW PAGES

void buildPatientPage()
{
    const int P = 0;

    makeLabel(P, "PATIENT DESK  -  request an ambulance", 30, 55, 420);

    makeLabel(P, "Patient name", 30, 98, 115);
    makeEdit(P, P_NAME, 150, 95, 300);
    makeLabel(P, "Symptoms", 30, 133, 115);
    makeEdit(P, P_SYMPTOMS, 150, 130, 300);
    makeLabel(P, "Blood group", 30, 168, 115);
    makeCombo(P, P_BLOOD, 150, 165, 120);
    makeLabel(P, "Your location", 30, 203, 115);
    makeCombo(P, P_HOUSE, 150, 200, 300);
    makeLabel(P, "How serious is it?", 30, 238, 120);
    makeCombo(P, P_COND, 150, 235, 300);
    makeButton(P, "Request Ambulance", P_SUBMIT, 150, 278, 200, 36);

    makeGroup(P, "Already sent a request?", 30, 345, 430, 100);
    makeLabel(P, "Patient ID", 45, 378, 70);
    makeEdit(P, P_PID, 120, 375, 80);
    makeButton(P, "Check status", P_STATUS, 215, 373, 105, 28);
    makeButton(P, "Cancel request", P_CANCEL, 330, 373, 115, 28);

    makeLabel(P, "DEMO SYSTEM. In a real emergency call 999 immediately.", 30, 470, 430);

    makeLabel(P, "Result & Live Route Map", 485, 55, 220);
    HWND result = makeLogBox(P, P_RESULT, 485, 80, 480, 225);
    SendMessageA(result, WM_SETFONT, (WPARAM)normalFont, TRUE);
    SetWindowTextA(result,
                   "Fill in the form on the left and press \"Request Ambulance\".\r\n\r\n"
                   "The system will:\r\n"
                   "  1. decide which hospital department you need,\r\n"
                   "  2. find the nearest hospital by road with a free bed,\r\n"
                   "  3. reserve the bed and a compatible blood unit,\r\n"
                   "  4. place you in the priority queue (most critical first).");

    // the map picture under the result box
    makeControl(P, "STATIC", "", SS_OWNERDRAW, 485, 312, 480, 348, P_CANVAS);

    // fill the combo boxes
    for (int i = 0; i < BLOOD_GROUP_COUNT; i++)
        addComboItem(P_BLOOD, bloodName(i));
    selectComboItem(P_BLOOD, 0);

    houseNodeCount = 0;
    for (int v = 0; v < sys.city.vertexCount(); v++)
    {
        if (sys.city.getType(v) == NT_HOUSE && houseNodeCount < 64)
        {
            addComboItem(P_HOUSE, sys.city.getName(v));
            houseNodes[houseNodeCount] = v;
            houseNodeCount++;
        }
    }
    if (houseNodeCount > 0)
        selectComboItem(P_HOUSE, 0);

    addComboItem(P_COND, "Mild - stable, can wait");
    addComboItem(P_COND, "Moderate - needs care soon");
    addComboItem(P_COND, "Severe - serious condition");
    addComboItem(P_COND, "Critical - life threatening");
    selectComboItem(P_COND, 1);
}

void buildLoginPage()
{
    const int P = 1;

    makeLabel(P, "ADMIN DESK  -  authorised staff only", 330, 200, 400);
    makeLabel(P, "Password", 330, 245, 70);
    makeControl(P, "EDIT", "", ES_PASSWORD | ES_AUTOHSCROLL | WS_TABSTOP, 405, 242, 220, 24, L_PASS);
    makeButton(P, "Login", L_LOGIN, 405, 280, 100, 30);
    makeLabel(P, "Default password: admin123  (change ADMIN_PASSWORD in gui_main.cpp)", 330, 330, 520);
}

void buildAdminPage()
{
    const int P = 2;

    // view buttons + big text box + map canvas
    makeButton(P, "Triage Queue", A_QUEUE, 440, 45, 98);
    makeButton(P, "Hospitals", A_HOSP, 543, 45, 98);
    makeButton(P, "Ambulances", A_AMB, 646, 45, 98);
    makeButton(P, "City Map", A_MAP, 749, 45, 98);
    makeButton(P, "Symptom Rules", A_SYM, 852, 45, 108);
    makeLogBox(P, A_LOG, 440, 82, 525, 560);
    makeControl(P, "STATIC", "", SS_OWNERDRAW, 440, 82, 525, 560, A_CANVAS);
    makeButton(P, "Logout", A_LOGOUT, 875, 650, 90, 28);

    // triage queue panel
    makeGroup(P, "Triage queue", 20, 45, 405, 135);
    makeButton(P, "Dispatch most critical patient", A_DISPATCH, 30, 65, 385, 30);
    makeLabel(P, "Patient ID", 30, 108, 62);
    makeEdit(P, A_SEV_ID, 95, 105, 60);
    makeLabel(P, "Severity", 165, 108, 52);
    makeEdit(P, A_SEV_VAL, 220, 105, 50);
    makeButton(P, "Update severity", A_SEV_BTN, 280, 103, 135, 26);
    makeButton(P, "Cancel this patient's call (uses Patient ID)", A_CANCEL, 30, 140, 385, 28);

    // bed availability panel
    makeGroup(P, "Bed availability", 20, 188, 405, 62);
    makeCombo(P, B_HOSP, 30, 212, 85);
    makeLabel(P, "Room", 122, 216, 36);
    makeEdit(P, B_ROOM, 160, 212, 50);
    makeLabel(P, "+/- beds", 218, 216, 52);
    makeEdit(P, B_DELTA, 272, 212, 40);
    makeButton(P, "Apply", B_APPLY, 322, 210, 93, 26);

    // add room panel
    makeGroup(P, "Add a new room", 20, 258, 405, 95);
    makeCombo(P, R_HOSP, 30, 281, 85);
    makeLabel(P, "Room #", 122, 285, 44);
    makeEdit(P, R_NUM, 168, 281, 50);
    makeLabel(P, "Dept", 226, 285, 32);
    makeCombo(P, R_DEPT, 260, 281, 155);
    makeCombo(P, R_BED, 30, 316, 120);
    makeLabel(P, "Total", 158, 320, 32);
    makeEdit(P, R_TOTAL, 192, 316, 36);
    makeLabel(P, "Free", 236, 320, 28);
    makeEdit(P, R_FREE, 266, 316, 36);
    makeButton(P, "Add room", R_ADD, 315, 314, 100);

    // blood bank panel
    makeGroup(P, "Blood bank", 20, 361, 405, 62);
    makeCombo(P, K_HOSP, 30, 385, 85);
    makeCombo(P, K_GROUP, 122, 385, 70);
    makeLabel(P, "+/- units", 200, 389, 56);
    makeEdit(P, K_DELTA, 258, 385, 44);
    makeButton(P, "Apply", K_APPLY, 312, 383, 103, 26);

    // ambulance panel
    makeGroup(P, "Ambulance fleet", 20, 431, 405, 62);
    makeCombo(P, M_AMB, 30, 455, 255);
    makeButton(P, "Mission complete", M_DONE, 295, 453, 120, 26);

    // road panel
    makeGroup(P, "City road network (see node ids in City Map)", 20, 501, 405, 100);
    makeLabel(P, "Node A", 30, 527, 44);
    makeEdit(P, G_A, 76, 524, 44);
    makeLabel(P, "Node B", 130, 527, 44);
    makeEdit(P, G_B, 176, 524, 44);
    makeLabel(P, "Length (m)", 228, 527, 66);
    makeEdit(P, G_LEN, 296, 524, 60);
    makeButton(P, "Set road length (add / update)", G_SET, 30, 560, 220);
    makeButton(P, "Close road", G_CLOSE, 260, 560, 155);

    // fill the combo boxes
    for (int i = 0; i < sys.hospCount; i++)
    {
        addComboItem(B_HOSP, sys.hospitals[i].id);
        addComboItem(R_HOSP, sys.hospitals[i].id);
        addComboItem(K_HOSP, sys.hospitals[i].id);
    }
    selectComboItem(B_HOSP, 0);
    selectComboItem(R_HOSP, 0);
    selectComboItem(K_HOSP, 0);

    for (int i = 0; i < DEPT_COUNT; i++)
        addComboItem(R_DEPT, DEPTS[i]);
    selectComboItem(R_DEPT, 0);

    for (int i = 0; i < BED_TYPE_COUNT; i++)
        addComboItem(R_BED, bedTypeName(i));
    selectComboItem(R_BED, 0);

    for (int i = 0; i < BLOOD_GROUP_COUNT; i++)
        addComboItem(K_GROUP, bloodName(i));
    selectComboItem(K_GROUP, 0);

    refreshAmbulanceCombo();
    SetWindowTextA(getControl(A_LOG),
                   "Welcome, administrator.\r\n\r\n"
                   "Use the buttons above to view data (including the visual City Map), "
                   "and the panels on the left to update it.");
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == WM_COMMAND)
    {
        if (HIWORD(wParam) == BN_CLICKED)
            onCommand((int)LOWORD(wParam));
        return 0;
    }

    if (message == WM_NOTIFY)
    {
        NMHDR *header = (NMHDR *)lParam;
        if (header->hwndFrom == tabControl && header->code == TCN_SELCHANGE)
            showPage();
        return 0;
    }

    if (message == WM_DRAWITEM)
    {
        DRAWITEMSTRUCT *item = (DRAWITEMSTRUCT *)lParam;
        if (item->CtlID == A_CANVAS)
        {
            drawCityMap(item->hDC, 525, 560, false);     // admin map (no routes)
            return TRUE;
        }
        if (item->CtlID == P_CANVAS)
        {
            drawCityMap(item->hDC, 480, 348, true);      // patient map (with routes)
            return TRUE;
        }
    }

    if (message == WM_DESTROY)
    {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, message, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR commandLine, int showMode)
{
    // tab control support
    INITCOMMONCONTROLSEX icc;
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_TAB_CLASSES;
    InitCommonControlsEx(&icc);

    // fonts
    NONCLIENTMETRICSA metrics;
    metrics.cbSize = sizeof(metrics);
    SystemParametersInfoA(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0);
    normalFont = CreateFontIndirectA(&metrics.lfMessageFont);
    monoFont = CreateFontA(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                           CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN, "Consolas");

    // load the city, hospitals, ambulances and rules
    sys.loadSampleData();

    // register the window class
    WNDCLASSA windowClass;
    memset(&windowClass, 0, sizeof(windowClass));
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = hInstance;
    windowClass.hCursor = LoadCursorA(NULL, (LPCSTR)IDC_ARROW);
    windowClass.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    windowClass.lpszClassName = "EmergencyDeskWndNoSTL";
    RegisterClassA(&windowClass);

    // create the main window
    const int WIDTH = 990;
    const int HEIGHT = 700;
    RECT area;
    area.left = 0;
    area.top = 0;
    area.right = WIDTH;
    area.bottom = HEIGHT;
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN;
    AdjustWindowRect(&area, style, FALSE);

    mainWindow = CreateWindowExA(0, "EmergencyDeskWndNoSTL", "Emergency Medical Dispatch System (Pure C++ / No STL)",
                                 style, CW_USEDEFAULT, CW_USEDEFAULT,
                                 area.right - area.left, area.bottom - area.top,
                                 NULL, NULL, hInstance, NULL);

    // the two tabs
    tabControl = CreateWindowExA(0, WC_TABCONTROLA, "", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS,
                                 0, 0, WIDTH, HEIGHT, mainWindow, (HMENU)(INT_PTR)ID_TAB, hInstance, NULL);
    SendMessageA(tabControl, WM_SETFONT, (WPARAM)normalFont, TRUE);

    TCITEMA tab;
    memset(&tab, 0, sizeof(tab));
    tab.mask = TCIF_TEXT;
    tab.pszText = (LPSTR)"  User Desk (Patient)  ";
    SendMessageA(tabControl, TCM_INSERTITEMA, 0, (LPARAM)&tab);
    tab.pszText = (LPSTR)"  Admin Desk  ";
    SendMessageA(tabControl, TCM_INSERTITEMA, 1, (LPARAM)&tab);

    // build all the controls, then show the first page
=======
// ------------------------------------------------------------------ helpers
// Run f() while std::cout is redirected; returns everything the core printed.
template <class F> static std::string captured(F f) {
    std::ostringstream ss;
    std::streambuf* old = std::cout.rdbuf(ss.rdbuf());
    f();
    std::cout.rdbuf(old);
    return ss.str();
}

static HWND ctl(int id) { return GetDlgItem(g_main, id); }

static void setText(HWND h, const std::string& s) {
    std::string t;
    for (size_t i = 0; i < s.size(); i++) {                 // edit controls need \r\n
        if (s[i] == '\n' && (i == 0 || s[i - 1] != '\r')) t += '\r';
        t += s[i];
    }
    SetWindowTextA(h, t.c_str());
}

static std::string getText(int id) {
    HWND h = ctl(id);
    int n = GetWindowTextLengthA(h);
    std::string s((size_t)n + 1, '\0');
    GetWindowTextA(h, &s[0], n + 1);
    s.resize((size_t)n);
    return s;
}

static std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && isspace((unsigned char)s[a])) a++;
    while (b > a && isspace((unsigned char)s[b - 1])) b--;
    return s.substr(a, b - a);
}

static void warn(const std::string& msg) { MessageBoxA(g_main, msg.c_str(), "Please check", MB_OK | MB_ICONWARNING); }

static bool getInt(int id, const char* what, int& out) {
    std::string s = trim(getText(id));
    char* end = nullptr;
    long v = strtol(s.c_str(), &end, 10);
    if (s.empty() || *end != '\0') { warn(std::string("Please enter a whole number for: ") + what); return false; }
    out = (int)v;
    return true;
}

static int comboSel(int id) { return (int)SendMessageA(ctl(id), CB_GETCURSEL, 0, 0); }

static void fillCombo(int id, const std::vector<std::string>& items, int keepSel = 0) {
    HWND h = ctl(id);
    SendMessageA(h, CB_RESETCONTENT, 0, 0);
    for (size_t i = 0; i < items.size(); i++) SendMessageA(h, CB_ADDSTRING, 0, (LPARAM)items[i].c_str());
    if (keepSel < 0 || keepSel >= (int)items.size()) keepSel = 0;
    if (!items.empty()) SendMessageA(h, CB_SETCURSEL, (WPARAM)keepSel, 0);
}

// ---- tiny control factory: every control belongs to a page so it can be shown/hidden
static HWND mk(int page, const char* cls, const char* text, DWORD style, int x, int y, int w, int h, int id = 0) {
    DWORD ex = (std::strcmp(cls, "EDIT") == 0) ? WS_EX_CLIENTEDGE : 0;
    HWND c = CreateWindowExA(ex, cls, text, WS_CHILD | WS_VISIBLE | style, x, y, w, h,
                             g_main, (HMENU)(INT_PTR)id, GetModuleHandleA(nullptr), nullptr);
    SendMessageA(c, WM_SETFONT, (WPARAM)g_font, TRUE);
    g_page[page].push_back(c);
    return c;
}
static HWND label(int p, const char* t, int x, int y, int w) { return mk(p, "STATIC", t, SS_LEFT, x, y, w, 20); }
static HWND edit(int p, int id, int x, int y, int w) { return mk(p, "EDIT", "", ES_AUTOHSCROLL | WS_TABSTOP, x, y, w, 24, id); }
static HWND button(int p, const char* t, int id, int x, int y, int w, int h = 28) {
    return mk(p, "BUTTON", t, BS_PUSHBUTTON | WS_TABSTOP, x, y, w, h, id);
}
static HWND combo(int p, int id, int x, int y, int w) {
    return mk(p, "COMBOBOX", "", CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP, x, y, w, 220, id);
}
static HWND group(int p, const char* t, int x, int y, int w, int h) { return mk(p, "BUTTON", t, BS_GROUPBOX, x, y, w, h); }
static HWND logBox(int p, int id, int x, int y, int w, int h) {
    HWND c = mk(p, "EDIT", "", ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | ES_AUTOHSCROLL | WS_VSCROLL | WS_HSCROLL,
                x, y, w, h, id);
    SendMessageA(c, WM_SETFONT, (WPARAM)g_mono, TRUE);
    SendMessageA(c, EM_SETLIMITTEXT, 2000000, 0);
    return c;
}

static void showPage() {
    int sel = TabCtrl_GetCurSel(g_tab);
    int active = (sel == 0) ? 0 : (g_admin ? 2 : 1);
    for (int p = 0; p < 3; p++)
        for (size_t i = 0; i < g_page[p].size(); i++) ShowWindow(g_page[p][i], p == active ? SW_SHOW : SW_HIDE);
}

// ------------------------------------------------------------ list refreshers
static void refreshAmbulanceCombo() {
    int keep = comboSel(M_AMB);
    std::vector<std::string> v;
    for (int i = 0; i < g_sys->ambulanceCount(); i++) {
        const Ambulance* a = g_sys->ambulanceAt(i);
        std::ostringstream o;
        o << a->id << ". " << a->name << " - "
          << (a->available ? "AVAILABLE" : "BUSY (patient #" + std::to_string(a->patientId) + ")");
        v.push_back(o.str());
    }
    fillCombo(M_AMB, v, keep);
}

// ============================================================================
//  PATIENT DESK logic
// ============================================================================
static std::string patientStatus(int id) {
    std::ostringstream o;
    Patient p;
    if (g_sys->queuedPatient(id, p)) {
        o << "Request status : WAITING FOR DISPATCH\n\n"
          << "Patient ID  : #" << p.id << "\n"
          << "Name        : " << p.name << "\n"
          << "Blood group : " << bloodName(p.bloodGroup) << "\n"
          << "Condition   : severity " << p.severity << "/100\n"
          << "Department  : " << p.department << "\n";
        if (p.hospitalIdx >= 0) {
            o << "Hospital    : " << p.hospitalName << "\n"
              << "Room        : " << p.roomNumber << " (" << bedTypeName(p.allocatedBed) << " bed reserved for you)\n";
            if (p.donorGroup >= 0) o << "Blood       : 1 unit of " << bloodName(p.donorGroup) << " reserved\n";
            else o << "Blood       : not in stock at this hospital - a transfer is being arranged\n";
        } else {
            o << "Hospital    : no suitable bed is free right now - you are on the waiting list\n";
        }
        o << "\nQueue size  : " << g_sys->queueSize() << " patient(s) waiting\n"
          << "The most critical patients are dispatched first.\n";
        return o.str();
    }
    for (int i = 0; i < g_sys->ambulanceCount(); i++) {
        const Ambulance* a = g_sys->ambulanceAt(i);
        if (!a->available && a->patientId == id) {
            o << "Request status : AMBULANCE DISPATCHED\n\n"
              << a->name << " is on its way to you (patient #" << id << ").\n"
              << "Please stay where you are and keep your phone close.\n";
            return o.str();
        }
    }
    return "No active request found for ID #" + std::to_string(id) +
           ".\n\nIt may already be completed, cancelled, or the ID is wrong.";
}

static std::string errorLines(const std::string& log) {
    std::istringstream in(log);
    std::string line, out;
    while (std::getline(in, line))
        if (line.find("ERROR") != std::string::npos || line.find("OVERFLOW") != std::string::npos) out += trim(line) + "\n";
    return out.empty() ? "Unknown problem. Please check the details and try again.\n" : out;
}

static void onPatientSubmit() {
    std::string name = trim(getText(P_NAME)), sym = trim(getText(P_SYMPTOMS));
    if (name.empty() || sym.empty()) { warn("Please enter the patient's name and the symptoms."); return; }
    int bi = comboSel(P_BLOOD), hi = comboSel(P_HOUSE), ci = comboSel(P_COND);
    if (bi < 0 || hi < 0 || ci < 0) { warn("Please choose blood group, location and how serious it is."); return; }

    int id = -1;
    std::string log = captured([&] {
        id = g_sys->registerEmergency(name, sym, bi, g_houseNodes[(size_t)hi], SEVERITY_LEVELS[ci]);
    });
    if (id < 0) {
        setText(ctl(P_RESULT), "Your request could NOT be registered:\n\n" + errorLines(log));
        return;
    }
    setText(ctl(P_RESULT),
            "YOUR REQUEST HAS BEEN REGISTERED.\n"
            "Please write down your Patient ID: #" + std::to_string(id) + "\n\n" + patientStatus(id));
    SetWindowTextA(ctl(P_PID), std::to_string(id).c_str());
    SetWindowTextA(ctl(P_NAME), "");
    SetWindowTextA(ctl(P_SYMPTOMS), "");
}

static void onPatientStatus() {
    int id;
    if (!getInt(P_PID, "Patient ID", id)) return;
    setText(ctl(P_RESULT), patientStatus(id));
}

static void onPatientCancel() {
    int id;
    if (!getInt(P_PID, "Patient ID", id)) return;
    if (MessageBoxA(g_main, "Cancel this emergency request?", "Confirm", MB_YESNO | MB_ICONQUESTION) != IDYES) return;
    bool ok = false;
    captured([&] { ok = g_sys->cancelEmergency(id); });
    setText(ctl(P_RESULT), ok ? "Request #" + std::to_string(id) + " has been cancelled and the reserved bed was released."
                              : "Request #" + std::to_string(id) + " was not found in the waiting queue.\n"
                                "(It may already have been dispatched.)");
}

// ============================================================================
//  ADMIN DESK logic
// ============================================================================
static void adminView(void (EmergencySystem::*fn)() const) {
    std::string out = captured([&] { (g_sys->*fn)(); });
    setText(ctl(A_LOG), out);
}

// Run an action that returns success/failure and show what the core printed.
template <class F> static void adminDo(F f) {
    bool ok = false;
    std::string out = captured([&] { ok = f(); });
    if (out.empty()) out = ok ? "Done." : "Action failed.";
    else if (!ok) out += "\n(Action failed - nothing was changed)\n";
    setText(ctl(A_LOG), out);
    refreshAmbulanceCombo();
}

static void onLogin() {
    if (getText(L_PASS) == ADMIN_PASSWORD) {
        g_admin = true;
        SetWindowTextA(ctl(L_PASS), "");
        showPage();
        refreshAmbulanceCombo();
        adminView(&EmergencySystem::showHospitals);
    } else {
        MessageBoxA(g_main, "Incorrect admin password.", "Admin Desk", MB_OK | MB_ICONERROR);
    }
}

static void onCommand(int id) {
    switch (id) {
    // ---------------------------------------------------------- patient desk
    case P_SUBMIT: onPatientSubmit(); break;
    case P_STATUS: onPatientStatus(); break;
    case P_CANCEL: onPatientCancel(); break;

    // ---------------------------------------------------------- admin login
    case L_LOGIN:  onLogin(); break;
    case A_LOGOUT: g_admin = false; showPage(); break;

    // ---------------------------------------------------------- admin views
    case A_QUEUE: adminView(&EmergencySystem::showQueue); break;
    case A_HOSP:  adminView(&EmergencySystem::showHospitals); break;
    case A_AMB:   refreshAmbulanceCombo(); adminView(&EmergencySystem::showAmbulances); break;
    case A_MAP:   adminView(&EmergencySystem::showMap); break;
    case A_SYM:   adminView(&EmergencySystem::showSymptomTable); break;

    // ---------------------------------------------------------- triage
    case A_DISPATCH: adminDo([&] { return g_sys->dispatchNext(); }); break;
    case A_SEV_BTN: {
        int pid, sev;
        if (!getInt(A_SEV_ID, "Patient ID", pid) || !getInt(A_SEV_VAL, "Severity", sev)) break;
        adminDo([&] { return g_sys->updateSeverity(pid, sev); });
        break;
    }
    case A_CANCEL: {
        int pid;
        if (!getInt(A_SEV_ID, "Patient ID", pid)) break;
        adminDo([&] { return g_sys->cancelEmergency(pid); });
        break;
    }

    // ---------------------------------------------------------- bed counts
    case B_APPLY: {
        int room, delta, h = comboSel(B_HOSP);
        if (h < 0 || !getInt(B_ROOM, "Room number", room) || !getInt(B_DELTA, "Change in free beds", delta)) break;
        std::string hid = g_sys->hospitalAt(h)->id;
        adminDo([&] { return g_sys->updateBedAvailability(hid, room, delta); });
        break;
    }

    // ---------------------------------------------------------- add a room
    case R_ADD: {
        int room, total, freeB, h = comboSel(R_HOSP), d = comboSel(R_DEPT), b = comboSel(R_BED);
        if (h < 0 || d < 0 || b < 0) break;
        if (!getInt(R_NUM, "Room number", room) || !getInt(R_TOTAL, "Total beds", total) ||
            !getInt(R_FREE, "Free beds", freeB)) break;
        Hospital* H = g_sys->hospitalAt(h);
        adminDo([&] { return H->addRoom(room, DEPTS[d], b, total, freeB); });
        break;
    }

    // ---------------------------------------------------------- blood bank
    case K_APPLY: {
        int delta, h = comboSel(K_HOSP), g = comboSel(K_GROUP);
        if (h < 0 || g < 0 || !getInt(K_DELTA, "Change in units", delta)) break;
        std::string hid = g_sys->hospitalAt(h)->id;
        adminDo([&] { return g_sys->updateBloodStock(hid, g, delta); });
        break;
    }

    // ---------------------------------------------------------- ambulances
    case M_DONE: {
        int sel = comboSel(M_AMB);
        if (sel < 0) break;
        int amb = g_sys->ambulanceAt(sel)->id;
        adminDo([&] { return g_sys->completeMission(amb); });
        break;
    }

    // ---------------------------------------------------------- roads
    case G_SET: case G_CLOSE: {
        int a, b, len = 0;
        if (!getInt(G_A, "Node A", a) || !getInt(G_B, "Node B", b)) break;
        if (id == G_SET && !getInt(G_LEN, "Length (m)", len)) break;
        Graph& g = g_sys->cityGraph();
        if (!g.isValid(a) || !g.isValid(b)) { warn("Node ids must be between 0 and " + std::to_string(g_sys->nodeCount() - 1) + "."); break; }
        if (id == G_SET) {
            adminDo([&] { return g.hasEdge(a, b) ? g.updateEdgeWeight(a, b, len) : g.addEdge(a, b, len); });
        } else {
            adminDo([&] { return g.removeEdge(a, b); });
        }
        break;
    }
    default: break;
    }
}

// ============================================================================
//  UI construction
// ============================================================================
static void buildPatientPage() {
    const int P = 0;
    label(P, "PATIENT DESK  -  request an ambulance", 30, 55, 420);

    label(P, "Patient name",       30, 98, 115);   edit(P, P_NAME,     150, 95, 300);
    label(P, "Symptoms",           30, 133, 115);  edit(P, P_SYMPTOMS, 150, 130, 300);
    label(P, "Blood group",        30, 168, 115);  combo(P, P_BLOOD,   150, 165, 120);
    label(P, "Your location",      30, 203, 115);  combo(P, P_HOUSE,   150, 200, 300);
    label(P, "How serious is it?", 30, 238, 120);  combo(P, P_COND,    150, 235, 300);
    button(P, "Request Ambulance", P_SUBMIT, 150, 278, 200, 36);

    group(P, "Already sent a request?", 30, 345, 430, 100);
    label(P, "Patient ID", 45, 378, 70);  edit(P, P_PID, 120, 375, 80);
    button(P, "Check status",   P_STATUS, 215, 373, 105, 28);
    button(P, "Cancel request", P_CANCEL, 330, 373, 115, 28);

    label(P, "DEMO SYSTEM. In a real emergency call 999 immediately.", 30, 470, 430);

    label(P, "Result", 485, 55, 100);
    HWND r = logBox(P, P_RESULT, 485, 80, 480, 560);
    SendMessageA(r, WM_SETFONT, (WPARAM)g_font, TRUE);
    setText(r, "Fill in the form on the left and press \"Request Ambulance\".\n\n"
               "The system will:\n"
               "  1. decide which hospital department you need,\n"
               "  2. find the nearest hospital by road with a free bed,\n"
               "  3. reserve the bed and a compatible blood unit,\n"
               "  4. place you in the priority queue (most critical first).");

    std::vector<std::string> blood;
    for (int i = 0; i < BLOOD_GROUP_COUNT; i++) blood.push_back(bloodName(i));
    fillCombo(P_BLOOD, blood);

    std::vector<std::string> houses;
    for (int v = 0; v < g_sys->nodeCount(); v++)
        if (g_sys->nodeType(v) == NT_HOUSE) { houses.push_back(g_sys->nodeName(v)); g_houseNodes.push_back(v); }
    fillCombo(P_HOUSE, houses);

    std::vector<std::string> cond;
    cond.push_back("Mild - stable, can wait");
    cond.push_back("Moderate - needs care soon");
    cond.push_back("Severe - serious condition");
    cond.push_back("Critical - life threatening");
    fillCombo(P_COND, cond, 1);
}

static void buildLoginPage() {
    const int P = 1;
    label(P, "ADMIN DESK  -  authorised staff only", 330, 200, 400);
    label(P, "Password", 330, 245, 70);
    HWND pw = mk(P, "EDIT", "", ES_PASSWORD | ES_AUTOHSCROLL | WS_TABSTOP, 405, 242, 220, 24, L_PASS);
    (void)pw;
    button(P, "Login", L_LOGIN, 405, 280, 100, 30);
    label(P, "Default password: admin123  (change ADMIN_PASSWORD in gui_main.cpp)", 330, 330, 520);
}

static void buildAdminPage() {
    const int P = 2;
    // ---------------- right side: views + output
    button(P, "Triage Queue",    A_QUEUE, 440, 45, 98);
    button(P, "Hospitals",       A_HOSP,  543, 45, 98);
    button(P, "Ambulances",      A_AMB,   646, 45, 98);
    button(P, "City Map",        A_MAP,   749, 45, 98);
    button(P, "Symptom Rules",   A_SYM,   852, 45, 108);
    logBox(P, A_LOG, 440, 82, 525, 560);
    button(P, "Logout", A_LOGOUT, 875, 650, 90, 28);

    // ---------------- triage
    group(P, "Triage queue", 20, 45, 405, 135);
    button(P, "Dispatch most critical patient", A_DISPATCH, 30, 65, 385, 30);
    label(P, "Patient ID", 30, 108, 62);   edit(P, A_SEV_ID, 95, 105, 60);
    label(P, "Severity", 165, 108, 52);    edit(P, A_SEV_VAL, 220, 105, 50);
    button(P, "Update severity", A_SEV_BTN, 280, 103, 135, 26);
    button(P, "Cancel this patient's call (uses Patient ID)", A_CANCEL, 30, 140, 385, 28);

    // ---------------- bed counts
    group(P, "Bed availability", 20, 188, 405, 62);
    combo(P, B_HOSP, 30, 212, 85);
    label(P, "Room", 122, 216, 36);        edit(P, B_ROOM, 160, 212, 50);
    label(P, "+/- beds", 218, 216, 52);    edit(P, B_DELTA, 272, 212, 40);
    button(P, "Apply", B_APPLY, 322, 210, 93, 26);

    // ---------------- add room
    group(P, "Add a new room", 20, 258, 405, 95);
    combo(P, R_HOSP, 30, 281, 85);
    label(P, "Room #", 122, 285, 44);     edit(P, R_NUM, 168, 281, 50);
    label(P, "Dept", 226, 285, 32);       combo(P, R_DEPT, 260, 281, 155);
    combo(P, R_BED, 30, 316, 120);
    label(P, "Total", 158, 320, 32);      edit(P, R_TOTAL, 192, 316, 36);
    label(P, "Free", 236, 320, 28);       edit(P, R_FREE, 266, 316, 36);
    button(P, "Add room", R_ADD, 315, 314, 100);

    // ---------------- blood bank
    group(P, "Blood bank", 20, 361, 405, 62);
    combo(P, K_HOSP, 30, 385, 85);
    combo(P, K_GROUP, 122, 385, 70);
    label(P, "+/- units", 200, 389, 56);  edit(P, K_DELTA, 258, 385, 44);
    button(P, "Apply", K_APPLY, 312, 383, 103, 26);

    // ---------------- ambulances
    group(P, "Ambulance fleet", 20, 431, 405, 62);
    combo(P, M_AMB, 30, 455, 255);
    button(P, "Mission complete", M_DONE, 295, 453, 120, 26);

    // ---------------- roads
    group(P, "City road network (see node ids in City Map)", 20, 501, 405, 100);
    label(P, "Node A", 30, 527, 44);   edit(P, G_A, 76, 524, 44);
    label(P, "Node B", 130, 527, 44);  edit(P, G_B, 176, 524, 44);
    label(P, "Length (m)", 228, 527, 66); edit(P, G_LEN, 296, 524, 60);
    button(P, "Set road length (add / update)", G_SET, 30, 560, 220);
    button(P, "Close road", G_CLOSE, 260, 560, 155);

    std::vector<std::string> ids;
    for (int i = 0; i < g_sys->hospitalCount(); i++) ids.push_back(g_sys->hospitalAt(i)->id);
    fillCombo(B_HOSP, ids); fillCombo(R_HOSP, ids); fillCombo(K_HOSP, ids);

    std::vector<std::string> depts;
    for (int i = 0; i < DEPT_COUNT; i++) depts.push_back(DEPTS[i]);
    fillCombo(R_DEPT, depts);

    std::vector<std::string> beds;
    for (int i = 0; i < BED_TYPE_COUNT; i++) beds.push_back(bedTypeName(i));
    fillCombo(R_BED, beds);

    std::vector<std::string> blood;
    for (int i = 0; i < BLOOD_GROUP_COUNT; i++) blood.push_back(bloodName(i));
    fillCombo(K_GROUP, blood);

    refreshAmbulanceCombo();
    setText(ctl(A_LOG), "Welcome, administrator.\n\nUse the buttons above to view data, and the panels on the left to update it.");
}

// ------------------------------------------------------------------ window proc
static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_COMMAND:
        if (HIWORD(wp) == BN_CLICKED) onCommand((int)LOWORD(wp));
        return 0;
    case WM_NOTIFY: {
        NMHDR* nh = (NMHDR*)lp;
        if (nh->hwndFrom == g_tab && nh->code == TCN_SELCHANGE) showPage();
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nShow) {
    INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_TAB_CLASSES };
    InitCommonControlsEx(&icc);

    NONCLIENTMETRICSA ncm;
    ncm.cbSize = sizeof(ncm);
    SystemParametersInfoA(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0);
    g_font = CreateFontIndirectA(&ncm.lfMessageFont);
    g_mono = CreateFontA(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                         CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN, "Consolas");

    g_sys = new EmergencySystem(50);
    captured([&] { g_sys->loadSampleData(); });

    WNDCLASSA wc;
    std::memset(&wc, 0, sizeof(wc));
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursorA(nullptr, (LPCSTR)IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = "EmergencyDeskWnd";
    RegisterClassA(&wc);

    const int CW = 990, CH = 700;
    RECT rc = { 0, 0, CW, CH };
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN;
    AdjustWindowRect(&rc, style, FALSE);
    g_main = CreateWindowExA(0, "EmergencyDeskWnd", "Emergency Medical Dispatch System", style,
                             CW_USEDEFAULT, CW_USEDEFAULT, rc.right - rc.left, rc.bottom - rc.top,
                             nullptr, nullptr, hInst, nullptr);

    g_tab = CreateWindowExA(0, WC_TABCONTROLA, "", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS, 0, 0, CW, CH,
                            g_main, (HMENU)(INT_PTR)ID_TAB, hInst, nullptr);
    SendMessageA(g_tab, WM_SETFONT, (WPARAM)g_font, TRUE);
    TCITEMA ti;
    std::memset(&ti, 0, sizeof(ti));
    ti.mask = TCIF_TEXT;
    ti.pszText = (LPSTR)"  User Desk (Patient)  ";
    SendMessageA(g_tab, TCM_INSERTITEMA, 0, (LPARAM)&ti);
    ti.pszText = (LPSTR)"  Admin Desk  ";
    SendMessageA(g_tab, TCM_INSERTITEMA, 1, (LPARAM)&ti);

>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
    buildPatientPage();
    buildLoginPage();
    buildAdminPage();
    showPage();

<<<<<<< HEAD
    ShowWindow(mainWindow, showMode);
    UpdateWindow(mainWindow);

    // message loop: runs until the window is closed
    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
=======
    ShowWindow(g_main, nShow);
    UpdateWindow(g_main);

    MSG m;
    while (GetMessageA(&m, nullptr, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    delete g_sys;
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
    return 0;
}
