<<<<<<< HEAD
// maxHeap.h - max heap for the triage queue (highest severity first)
=======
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
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
#ifndef MAXHEAP_H
#define MAXHEAP_H

#include "Patient.h"
<<<<<<< HEAD

const int MAX_PATIENTS = 100;

class MaxHeap
{
private:
    Patient data[MAX_PATIENTS];
    int count;
    int capacity;

    // true if patient a should be served before patient b
    bool higher(Patient &a, Patient &b)
    {
        if (a.severity != b.severity)
            return a.severity > b.severity;
        return a.arrivalSeq < b.arrivalSeq;
    }

    void swapAt(int i, int j)
    {
        Patient temp = data[i];
        data[i] = data[j];
        data[j] = temp;
    }

    // move a patient UP until the heap rule is true again
    void heapifyUp(int i)
    {
        while (i > 0)
        {
            int parent = (i - 1) / 2;
            if (higher(data[i], data[parent]))
            {
                swapAt(i, parent);
                i = parent;
            }
            else
                break;
        }
    }

    // move a patient DOWN until the heap rule is true again
    void heapifyDown(int i)
    {
        while (true)
        {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int best = i;

            if (left < count && higher(data[left], data[best]))
                best = left;
            if (right < count && higher(data[right], data[best]))
                best = right;

            if (best == i)
                break;

=======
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
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
            swapAt(i, best);
            i = best;
        }
    }

<<<<<<< HEAD
public:
    MaxHeap(int cap = 50)
    {
        count = 0;
        capacity = cap;
        if (capacity > MAX_PATIENTS)
            capacity = MAX_PATIENTS;
        if (capacity < 1)
            capacity = 1;
    }

    bool isEmpty()
    {
        return count == 0;
    }

    bool isFull()
    {
        return count == capacity;
    }

    int size()
    {
        return count;
    }

    int getCapacity()
    {
        return capacity;
    }

    bool insert(Patient p)
    {
        if (isFull())
        {
            printf("  [MaxHeap] OVERFLOW: heap is full (capacity %d). Patient #%d rejected.\n", capacity, p.id);
            return false;
        }
        if (p.severity < 1 || p.severity > 100)
        {
            printf("  [MaxHeap] ERROR: severity must be 1..100 (got %d).\n", p.severity);
            return false;
        }
        if (findIndex(p.id) != -1)
        {
            printf("  [MaxHeap] ERROR: patient id #%d already exists.\n", p.id);
            return false;
        }

        data[count] = p;
        heapifyUp(count);
        count++;
        return true;
    }

    bool extractMax(Patient &out)
    {
        if (isEmpty())
        {
            printf("  [MaxHeap] UNDERFLOW: cannot extract from an empty heap.\n");
            return false;
        }

        out = data[0];
        count--;
        if (count > 0)
        {
            data[0] = data[count];
=======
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
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
            heapifyDown(0);
        }
        return true;
    }

<<<<<<< HEAD
    bool peekMax(Patient &out)
    {
        if (isEmpty())
        {
            printf("  [MaxHeap] UNDERFLOW: heap is empty, nothing to peek.\n");
=======
    // ---- PEEK ------------------------------------------------------------
    bool peekMax(Patient& out) const {
        if (isEmpty()) {
            std::cout << "  [MaxHeap] UNDERFLOW: heap is empty, nothing to peek.\n";
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
            return false;
        }
        out = data[0];
        return true;
    }

<<<<<<< HEAD
    int findIndex(int id)
    {
        for (int i = 0; i < count; i++)
            if (data[i].id == id)
                return i;
        return -1;
    }

    bool search(int id, Patient &out)
    {
        int i = findIndex(id);
        if (i == -1)
            return false;
=======
    // ---- SEARCH ----------------------------------------------------------
    int findIndex(int id) const {
        int* q = pos.searchResource(key(id));      // O(1) average
        return q ? *q : -1;
    }
    bool search(int id, Patient& out) const {
        int i = findIndex(id);
        if (i == -1) return false;
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
        out = data[i];
        return true;
    }

<<<<<<< HEAD
    bool updateSeverity(int id, int newSeverity)
    {
        if (isEmpty())
        {
            printf("  [MaxHeap] ERROR: heap is empty, nothing to update.\n");
            return false;
        }
        if (newSeverity < 1 || newSeverity > 100)
        {
            printf("  [MaxHeap] ERROR: severity must be 1..100 (got %d).\n", newSeverity);
            return false;
        }
        int i = findIndex(id);
        if (i == -1)
        {
            printf("  [MaxHeap] NOT FOUND: patient #%d is not in the queue.\n", id);
            return false;
        }

        data[i].severity = newSeverity;
        heapifyUp(i);
        heapifyDown(findIndex(id));
        return true;
    }

    bool removeById(int id, Patient *removed = NULL)
    {
        if (isEmpty())
        {
            printf("  [MaxHeap] UNDERFLOW: heap is empty, nothing to remove.\n");
            return false;
        }
        int i = findIndex(id);
        if (i == -1)
        {
            printf("  [MaxHeap] NOT FOUND: patient #%d is not in the queue.\n", id);
            return false;
        }

        if (removed != NULL)
            *removed = data[i];

        count--;
        if (i < count)
        {
            int movedId = data[count].id;      // the patient we moved into the gap
            data[i] = data[count];
            heapifyUp(i);
            heapifyDown(findIndex(movedId));
=======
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
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
        }
        return true;
    }

<<<<<<< HEAD
    // (insertion sort on a copy, the heap itself is not changed)
    int getSortedPatients(Patient out[], int maxOut)
    {
        int n = count;
        if (n > maxOut)
            n = maxOut;

        for (int i = 0; i < n; i++)
            out[i] = data[i];

        for (int i = 1; i < n; i++)
        {
            Patient key = out[i];
            int j = i - 1;
            while (j >= 0 && higher(key, out[j]))
            {
                out[j + 1] = out[j];
                j--;
            }
            out[j + 1] = key;
        }
        return n;
    }

    // console display of the whole queue
    void display()
    {
        if (isEmpty())
        {
            printf("  (triage queue is empty)\n");
            return;
        }
        Patient sorted[MAX_PATIENTS];
        int n = getSortedPatients(sorted, MAX_PATIENTS);
        for (int i = 0; i < n; i++)
        {
            printf(" %2d.", i + 1);
            printPatientRow(sorted[i]);
=======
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
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
        }
    }
};

#endif
