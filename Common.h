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
    printLine('=');
}

#endif
