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
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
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
    A_DISPATCH, A_SEV_ID, A_SEV_VAL, A_SEV_BTN, A_CANCEL,
    B_HOSP, B_ROOM, B_DELTA, B_APPLY,
    R_HOSP, R_NUM, R_DEPT, R_BED, R_TOTAL, R_FREE, R_ADD,
    K_HOSP, K_GROUP, K_DELTA, K_APPLY,
    M_AMB, M_DONE,
    G_A, G_B, G_LEN, G_SET, G_CLOSE
};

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

    buildPatientPage();
    buildLoginPage();
    buildAdminPage();
    showPage();

    ShowWindow(g_main, nShow);
    UpdateWindow(g_main);

    MSG m;
    while (GetMessageA(&m, nullptr, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    delete g_sys;
    return 0;
}
