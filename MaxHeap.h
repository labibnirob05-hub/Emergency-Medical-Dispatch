// maxHeap.h - max heap for the triage queue (highest severity first)
#ifndef MAXHEAP_H
#define MAXHEAP_H

#include "Patient.h"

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

            swapAt(i, best);
            i = best;
        }
    }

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
            heapifyDown(0);
        }
        return true;
    }

    bool peekMax(Patient &out)
    {
        if (isEmpty())
        {
            printf("  [MaxHeap] UNDERFLOW: heap is empty, nothing to peek.\n");
            return false;
        }
        out = data[0];
        return true;
    }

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
        out = data[i];
        return true;
    }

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
        }
        return true;
    }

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
        }
    }
};

#endif
