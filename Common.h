<<<<<<< HEAD
// common.h - constants and small helper functions
#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

const int INF_DIST = 1000000000;     // "infinity" distance for Dijkstra (meters)

const int BED_ICU = 0;
const int BED_CCU = 1;
const int BED_EMERGENCY = 2;
const int BED_GENERAL_O2 = 3;
const int BED_TYPE_COUNT = 4;

const char *bedNames[4] = {"ICU", "CCU", "Emergency", "General (Oxygen)"};

const char *bedTypeName(int type)
{
    if (type >= 0 && type < BED_TYPE_COUNT)
        return bedNames[type];
    return "Unknown";
}

const int BLOOD_GROUP_COUNT = 8;     // A+, A-, B+, B-, AB+, AB-, O+, O-

const char *bloodNames[8] = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};

const char *bloodName(int group)
{
    if (group >= 0 && group < BLOOD_GROUP_COUNT)
        return bloodNames[group];
    return "??";
}

int bloodIndex(const char text[])
{
    char clean[16];
    int k = 0;

    if (text == NULL)
        return -1;

    for (int i = 0; text[i] != '\0' && k < 15; i++)
    {
        if (!isspace((unsigned char)text[i]))
        {
            clean[k] = (char)toupper((unsigned char)text[i]);
            k++;
        }
    }
    clean[k] = '\0';

    for (int i = 0; i < BLOOD_GROUP_COUNT; i++)
    {
        if (strcmp(clean, bloodNames[i]) == 0)
            return i;
    }
    return -1;
}

// which donor groups can a patient safely receive?
// each row ends with -1
const int donorTable[8][9] =
{
    /* A+  */ {0, 1, 6, 7, -1},
    /* A-  */ {1, 7, -1},
    /* B+  */ {2, 3, 6, 7, -1},
    /* B-  */ {3, 7, -1},
    /* AB+ */ {4, 5, 0, 1, 2, 3, 6, 7, -1},
    /* AB- */ {5, 1, 3, 7, -1},
    /* O+  */ {6, 7, -1},
    /* O-  */ {7, -1}
};

// fills donors[] and returns how many donor groups were written
int bloodDonors(int recipient, int donors[])
{
    int n = 0;

    if (recipient < 0 || recipient >= BLOOD_GROUP_COUNT)
        return 0;

    while (donorTable[recipient][n] != -1)
    {
        donors[n] = donorTable[recipient][n];
        n++;
    }
    return n;
}

// safe text copy: never writes more than 'size' characters
void copyStr(char dest[], const char source[], int size)
{
    if (dest == NULL || size <= 0)
        return;

    if (source == NULL)
    {
        dest[0] = '\0';
        return;
    }

    strncpy(dest, source, size - 1);
    dest[size - 1] = '\0';
}

// copies text and changes every letter to lower case
void toLowerCopy(char dest[], const char source[], int size)
{
    int i = 0;

    if (dest == NULL || size <= 0)
        return;

    if (source == NULL)
    {
        dest[0] = '\0';
        return;
    }

    while (source[i] != '\0' && i < size - 1)
    {
        dest[i] = (char)tolower((unsigned char)source[i]);
        i++;
    }
    dest[i] = '\0';
}

int etaMinutes(int meters)
{
    double minutes = meters * 3.0 / 2000.0;
    int whole = (int)minutes;

    if (whole < minutes)
        whole++;
    return whole;
}

void printLine(char c = '=', int n = 74)
{
    for (int i = 0; i < n; i++)
        putchar(c);
    putchar('\n');
}

void printBanner(const char title[])
{
    putchar('\n');
    printLine('=');
    printf("  %s\n", title);
=======
// ============================================================================
//  Common.h  -  Shared constants, enums and tiny helpers
//  Emergency Medical Dispatch, Triage, and Hospital Resource Management System
//  CSE 2103 - Data Structures Lab
// ============================================================================
#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>

const int INF_DIST = 1000000000;      // "infinity" for Dijkstra (meters)

// ---------------------------------------------------------------- Bed types
enum BedType { BED_ICU = 0, BED_CCU = 1, BED_EMERGENCY = 2, BED_GENERAL_O2 = 3, BED_TYPE_COUNT = 4 };

inline const char* bedTypeName(int t) {
    static const char* n[] = { "ICU", "CCU", "Emergency", "General (Oxygen)" };
    return (t >= 0 && t < BED_TYPE_COUNT) ? n[t] : "Unknown";
}

// -------------------------------------------------------------- Blood groups
const int BLOOD_GROUP_COUNT = 8;   // A+, A-, B+, B-, AB+, AB-, O+, O-

inline const char* bloodName(int g) {
    static const char* n[] = { "A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-" };
    return (g >= 0 && g < BLOOD_GROUP_COUNT) ? n[g] : "??";
}

// Parse text such as "a+", "AB-", " o+ " -> index 0..7, or -1 if invalid.
inline int bloodIndex(const std::string& s) {
    std::string t;
    for (size_t i = 0; i < s.size(); i++)
        if (!isspace((unsigned char)s[i])) t += (char)toupper((unsigned char)s[i]);
    for (int i = 0; i < BLOOD_GROUP_COUNT; i++)
        if (t == bloodName(i)) return i;
    return -1;
}

// Donor groups a recipient can safely receive, exact match FIRST, then substitutes.
// Fills out[] and returns how many donors were written (max 8).   Time: O(1)
inline int bloodDonors(int recipient, int out[]) {
    static const int T[BLOOD_GROUP_COUNT][9] = {
        /* A+  */ { 0, 1, 6, 7, -1 },
        /* A-  */ { 1, 7, -1 },
        /* B+  */ { 2, 3, 6, 7, -1 },
        /* B-  */ { 3, 7, -1 },
        /* AB+ */ { 4, 5, 0, 1, 2, 3, 6, 7, -1 },
        /* AB- */ { 5, 1, 3, 7, -1 },
        /* O+  */ { 6, 7, -1 },
        /* O-  */ { 7, -1 } };
    if (recipient < 0 || recipient >= BLOOD_GROUP_COUNT) return 0;
    int n = 0;
    while (T[recipient][n] != -1) { out[n] = T[recipient][n]; n++; }
    return n;
}

// ---------------------------------------------------------------- Utilities
inline std::string toLower(std::string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

// Approximate ambulance ETA in minutes at 40 km/h (rounded up).
inline int etaMinutes(int meters) {
    long long m = meters;
    return (int)((m * 3 + 1999) / 2000);
}

inline void printLine(char c = '=', int n = 74) { std::cout << std::string(n, c) << "\n"; }

inline void printBanner(const std::string& title) {
    std::cout << "\n";
    printLine('=');
    std::cout << "  " << title << "\n";
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
    printLine('=');
}

#endif
