// ============================================================================
//  MaxHeap.h  -  Custom array-based Max-Heap  (Patient Triage System)
//
//  The patient with the HIGHEST severity score is always at the root.
//  Ties are broken by arrival order (earlier call is served first).
//  No STL container is used: storage is a raw dynamic array of Patient.
//
//  A custom HashTable<int> (patient id -> heap index) is kept in sync with the
//  array, so duplicate checks, searches and updates by id need no O(n) scan.
//
//  Complexity summary (n = number of patients in the heap; hash ops are O(1) average)
//  -------------------------------------------------------------------------
//  insert()          Time O(log n)           Space O(1) extra
//  extractMax()      Time O(log n)           Space O(1) extra
//  peekMax()         Time O(1)               Space O(1)
//  heapifyUp/Down()  Time O(log n)           Space O(1)  (iterative)
//  search(id)        Time O(1) average       Space O(1)
//  updateSeverity()  Time O(log n)           Space O(1)
//  removeById()      Time O(log n)           Space O(1)
//  display()         Time O(n log n)         Space O(n)  (non-destructive copy)
//  Whole structure   Space O(capacity) for the array + O(n) for the index
// ============================================================================
#ifndef MAXHEAP_H
#define MAXHEAP_H

#include "Patient.h"
#include "HashTable.h"

class MaxHeap {
private:
    Patient* data;
    int      capacity;
    int      count;
    HashTable<int> pos;      // patient id -> current index in data[]

    static std::string key(int id) { return std::to_string(id); }
    void setPos(int id, int idx) { int* q = pos.searchResource(key(id)); if (q) *q = idx; }

    // Priority order: higher severity first; equal severity -> earlier arrival.
    static bool higher(const Patient& a, const Patient& b) {
        if (a.severity != b.severity) return a.severity > b.severity;
        return a.arrivalSeq < b.arrivalSeq;
    }

    void swapAt(int i, int j) {
        Patient t = data[i]; data[i] = data[j]; data[j] = t;
        setPos(data[i].id, i); setPos(data[j].id, j);          // keep the index in sync
    }

    // Move element i UP until its parent has higher priority.  O(log n)
    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (higher(data[i], data[parent])) { swapAt(i, parent); i = parent; }
            else break;
        }
    }

    // Move element i DOWN until both children have lower priority.  O(log n)
    void heapifyDown(int i) {
        for (;;) {
            int l = 2 * i + 1, r = l + 1, best = i;
            if (l < count && higher(data[l], data[best])) best = l;
            if (r < count && higher(data[r], data[best])) best = r;
            if (best == i) break;
            swapAt(i, best);
            i = best;
        }
    }

    // Internal push without duplicate check (used by display()).
    void rawPush(const Patient& p) { data[count] = p; pos.insertResource(key(p.id), count); heapifyUp(count); count++; }

    MaxHeap(const MaxHeap&);              // non-copyable (owns raw memory)
    MaxHeap& operator=(const MaxHeap&);

public:
    explicit MaxHeap(int cap = 50) : data(nullptr), capacity(cap > 0 ? cap : 1), count(0), pos(16) {
        data = new Patient[capacity];
    }
    ~MaxHeap() { delete[] data; }

    bool isEmpty() const { return count == 0; }
    bool isFull()  const { return count == capacity; }
    int  size()    const { return count; }
    int  getCapacity() const { return capacity; }

    // ---- INSERT ----------------------------------------------------------
    // Edge cases: overflow (heap full), duplicate patient id, invalid severity.
    bool insert(const Patient& p) {
        if (isFull()) {
            std::cout << "  [MaxHeap] OVERFLOW: heap is full (capacity " << capacity
                      << "). Patient #" << p.id << " rejected.\n";
            return false;
        }
        if (p.severity < 1 || p.severity > 100) {
            std::cout << "  [MaxHeap] ERROR: severity must be 1..100 (got " << p.severity << ").\n";
            return false;
        }
        if (findIndex(p.id) != -1) {
            std::cout << "  [MaxHeap] ERROR: patient id #" << p.id << " already exists.\n";
            return false;
        }
        rawPush(p);               // place at the end and bubble up
        return true;
    }

    // ---- EXTRACT-MAX -----------------------------------------------------
    // Edge case: underflow (heap empty).
    bool extractMax(Patient& out) {
        if (isEmpty()) {
            std::cout << "  [MaxHeap] UNDERFLOW: cannot extract from an empty heap.\n";
            return false;
        }
        out = data[0];
        pos.removeResource(key(out.id));
        count--;
        if (count > 0) {
            data[0] = data[count];   // last element becomes the root
            setPos(data[0].id, 0);
            heapifyDown(0);
        }
        return true;
    }

    // ---- PEEK ------------------------------------------------------------
    bool peekMax(Patient& out) const {
        if (isEmpty()) {
            std::cout << "  [MaxHeap] UNDERFLOW: heap is empty, nothing to peek.\n";
            return false;
        }
        out = data[0];
        return true;
    }

    // ---- SEARCH ----------------------------------------------------------
    int findIndex(int id) const {
        int* q = pos.searchResource(key(id));      // O(1) average
        return q ? *q : -1;
    }
    bool search(int id, Patient& out) const {
        int i = findIndex(id);
        if (i == -1) return false;
        out = data[i];
        return true;
    }

    // ---- UPDATE ----------------------------------------------------------
    // Change a patient's severity and restore the heap property.
    // Edge cases: empty heap, patient not found, severity outside 1..100.
    bool updateSeverity(int id, int newSeverity) {
        if (isEmpty()) {
            std::cout << "  [MaxHeap] ERROR: heap is empty, nothing to update.\n";
            return false;
        }
        if (newSeverity < 1 || newSeverity > 100) {
            std::cout << "  [MaxHeap] ERROR: severity must be 1..100 (got " << newSeverity << ").\n";
            return false;
        }
        int i = findIndex(id);
        if (i == -1) {
            std::cout << "  [MaxHeap] NOT FOUND: patient #" << id << " is not in the queue.\n";
            return false;
        }
        int old = data[i].severity;
        data[i].severity = newSeverity;
        if (newSeverity > old) heapifyUp(i); else heapifyDown(i);
        return true;
    }

    // ---- DELETE (arbitrary patient, e.g. cancelled call) ------------------
    bool removeById(int id, Patient* removed = nullptr) {
        if (isEmpty()) {
            std::cout << "  [MaxHeap] UNDERFLOW: heap is empty, nothing to remove.\n";
            return false;
        }
        int i = findIndex(id);
        if (i == -1) {
            std::cout << "  [MaxHeap] NOT FOUND: patient #" << id << " is not in the queue.\n";
            return false;
        }
        if (removed) *removed = data[i];
        pos.removeResource(key(id));
        count--;
        if (i < count) {
            data[i] = data[count];
            setPos(data[i].id, i);
            heapifyUp(i); heapifyDown(i);
        }
        return true;
    }

    // ---- TRAVERSE --------------------------------------------------------
    // Prints patients in priority order WITHOUT modifying the heap
    // (builds a temporary heap and extracts from it).
    void display() const {
        if (isEmpty()) { std::cout << "  (triage queue is empty)\n"; return; }
        MaxHeap tmp(count);
        for (int i = 0; i < count; i++) tmp.rawPush(data[i]);
        int rank = 1;
        Patient p;
        while (!tmp.isEmpty()) {
            tmp.extractMax(p);
            std::cout << " " << std::setw(2) << rank++ << ".";
            p.printRow();
        }
    }
};

#endif
