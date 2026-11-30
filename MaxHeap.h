#ifndef MAXHEAP_H
#define MAXHEAP_H

#include <iostream>
#include "Patient.h"
using namespace std;

// Array-based max-heap. No STL containers are used.
class MaxHeap {
private:
    Patient* data;
    int capacity;
    int count;

    void swapPatients(Patient &a, Patient &b) {
        Patient temp = a;
        a = b;
        b = temp;
    }

public:
    MaxHeap(int maxSize = 100) {
        capacity = maxSize;
        count = 0;
        data = new Patient[capacity];
    }

    ~MaxHeap() { delete[] data; }

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == capacity; }
    int size() const { return count; }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (data[parent].severity >= data[index].severity) break;
            swapPatients(data[parent], data[index]);
            index = parent;
        }
    }

    void heapifyDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int largest = index;

            if (left < count && data[left].severity > data[largest].severity)
                largest = left;
            if (right < count && data[right].severity > data[largest].severity)
                largest = right;

            if (largest == index) break;
            swapPatients(data[index], data[largest]);
            index = largest;
        }
    }

    bool insert(const Patient &patient) {
        if (isFull()) {
            cout << "Heap overflow: patient queue is full.\n";
            return false;
        }
        data[count] = patient;
        heapifyUp(count);
        count++;
        return true;
    }

    bool peekMax(Patient &result) const {
        if (isEmpty()) {
            cout << "Heap is empty: no patient to peek.\n";
            return false;
        }
        result = data[0];
        return true;
    }

    bool extractMax(Patient &result) {
        if (isEmpty()) {
            cout << "Heap underflow: no patient to dispatch.\n";
            return false;
        }
        result = data[0];
        count--;
        if (count > 0) {
            data[0] = data[count];
            heapifyDown(0);
        }
        return true;
    }

    bool updateSeverity(int patientId, int newSeverity) {
        if (newSeverity < 1 || newSeverity > 100) {
            cout << "Severity must be from 1 to 100.\n";
            return false;
        }
        for (int i = 0; i < count; i++) {
            if (data[i].id == patientId) {
                int oldSeverity = data[i].severity;
                data[i].severity = newSeverity;
                if (newSeverity > oldSeverity) heapifyUp(i);
                else if (newSeverity < oldSeverity) heapifyDown(i);
                return true;
            }
        }
        cout << "Patient ID not found in heap.\n";
        return false;
    }

    bool search(int patientId, Patient &result) const {
        for (int i = 0; i < count; i++) {
            if (data[i].id == patientId) {
                result = data[i];
                return true;
            }
        }
        return false;
    }

    void display() const {
        if (isEmpty()) {
            cout << "No patients are waiting.\n";
            return;
        }
        cout << "\nWaiting patients (heap array order):\n";
        for (int i = 0; i < count; i++) {
            cout << "ID: " << data[i].id << " | Name: " << data[i].name
                 << " | Severity: " << data[i].severity << "\n";
        }
    }
};

#endif
