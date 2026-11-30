#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <iostream>
#include <string>
#include "Patient.h"
using namespace std;

// Custom separate-chaining hash table for hospital rooms/resources.
// Room number is the key. Each bucket has a manually managed linked list.
class HashTable {
private:
    struct Entry {
        HospitalRoom room;
        Entry* next;
        Entry(const HospitalRoom &r) : room(r), next(0) {}
    };

    Entry** buckets;
    int bucketCount;

    int hash(int roomNumber) const {
        if (roomNumber < 0) roomNumber = -roomNumber;
        return roomNumber % bucketCount;
    }

public:
    HashTable(int size = 17) {
        bucketCount = size;
        buckets = new Entry*[bucketCount];
        for (int i = 0; i < bucketCount; i++) buckets[i] = 0;
    }

    ~HashTable() {
        for (int i = 0; i < bucketCount; i++) {
            Entry* current = buckets[i];
            while (current != 0) {
                Entry* old = current;
                current = current->next;
                delete old;
            }
        }
        delete[] buckets;
    }

    bool insertResource(const HospitalRoom &room) {
        int index = hash(room.roomNumber);
        Entry* current = buckets[index];
        while (current != 0) {
            if (current->room.roomNumber == room.roomNumber) {
                cout << "Room number already exists.\n";
                return false;
            }
            current = current->next;
        }
        Entry* entry = new Entry(room);
        entry->next = buckets[index];
        buckets[index] = entry;
        return true;
    }

    bool searchResource(int roomNumber, HospitalRoom &result) const {
        int index = hash(roomNumber);
        Entry* current = buckets[index];
        while (current != 0) {
            if (current->room.roomNumber == roomNumber) {
                result = current->room;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    bool updateAvailability(int roomNumber, bool free, bool doctorAvailable) {
        int index = hash(roomNumber);
        Entry* current = buckets[index];
        while (current != 0) {
            if (current->room.roomNumber == roomNumber) {
                current->room.free = free;
                current->room.doctorAvailable = doctorAvailable;
                return true;
            }
            current = current->next;
        }
        cout << "Room not found.\n";
        return false;
    }

    bool allocateRoom(const string &department, const string &bedType,
                      HospitalRoom &allocated) {
        // Search all buckets because department and bed type are not the key.
        for (int i = 0; i < bucketCount; i++) {
            Entry* current = buckets[i];
            while (current != 0) {
                if (current->room.department == department &&
                    current->room.bedType == bedType &&
                    current->room.free && current->room.doctorAvailable) {
                    current->room.free = false;
                    allocated = current->room;
                    return true;
                }
                current = current->next;
            }
        }
        return false;
    }

    bool releaseRoom(int roomNumber) {
        int index = hash(roomNumber);
        Entry* current = buckets[index];
        while (current != 0) {
            if (current->room.roomNumber == roomNumber) {
                current->room.free = true;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    void displayInventory() const {
        cout << "\nHospital room inventory:\n";
        bool any = false;
        for (int i = 0; i < bucketCount; i++) {
            Entry* current = buckets[i];
            while (current != 0) {
                any = true;
                cout << "Room " << current->room.roomNumber
                     << " | Department: " << current->room.department
                     << " | Bed: " << current->room.bedType
                     << " | " << (current->room.free ? "FREE" : "OCCUPIED")
                     << " | Doctor: "
                     << (current->room.doctorAvailable ? "AVAILABLE" : "UNAVAILABLE")
                     << "\n";
                current = current->next;
            }
        }
        if (!any) cout << "No room resources recorded.\n";
    }
};

#endif
