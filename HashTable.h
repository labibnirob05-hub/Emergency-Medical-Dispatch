// hashTable.h - hash table with linear probing (text key -> number)
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Common.h"

const int HASH_SIZE = 101;     // number of slots (a prime number works well)

class HashTable
{
private:
    char keys[HASH_SIZE][24];
    int values[HASH_SIZE];
    int used[HASH_SIZE];       // 0 = empty slot, 1 = slot in use
    int count;

    // turns a text key into a slot number (djb2 hash)
    int hashKey(const char key[])
    {
        unsigned int h = 5381;
        for (int i = 0; key[i] != '\0'; i++)
            h = h * 33 + (unsigned char)key[i];
        return (int)(h % HASH_SIZE);
    }

    int findSlot(const char key[])
    {
        int start = hashKey(key);
        for (int i = 0; i < HASH_SIZE; i++)
        {
            int pos = (start + i) % HASH_SIZE;
            if (used[pos] == 0)
                return -1;                  // empty slot: key cannot be later
            if (strcmp(keys[pos], key) == 0)
                return pos;
        }
        return -1;
    }

public:
    HashTable()
    {
        clear();
    }

    void clear()
    {
        count = 0;
        for (int i = 0; i < HASH_SIZE; i++)
        {
            keys[i][0] = '\0';
            values[i] = -1;
            used[i] = 0;
        }
    }

    int size()
    {
        return count;
    }

    // INSERT. Rejects a duplicate key or a full table
    bool insertKey(const char key[], int value)
    {
        if (key == NULL || key[0] == '\0')
            return false;

        if (findSlot(key) != -1)
        {
            printf("  [HashTable] DUPLICATE: key '%s' already exists.\n", key);
            return false;
        }
        if (count >= HASH_SIZE)
        {
            printf("  [HashTable] FULL: cannot insert '%s'.\n", key);
            return false;
        }

        int start = hashKey(key);
        for (int i = 0; i < HASH_SIZE; i++)
        {
            int pos = (start + i) % HASH_SIZE;
            if (used[pos] == 0)
            {
                copyStr(keys[pos], key, 24);
                values[pos] = value;
                used[pos] = 1;
                count++;
                return true;
            }
        }
        return false;
    }

    int searchKey(const char key[])
    {
        int pos = findSlot(key);
        if (pos == -1)
            return -1;
        return values[pos];
    }

    // UPDATE. Replaces the value of an existing key
    bool updateValue(const char key[], int value)
    {
        int pos = findSlot(key);
        if (pos == -1)
        {
            printf("  [HashTable] NOT FOUND: key '%s'.\n", key);
            return false;
        }
        values[pos] = value;
        return true;
    }

    void displayStats()
    {
        int longest = 0;
        int run = 0;
        for (int i = 0; i < HASH_SIZE; i++)
        {
            if (used[i] == 1)
            {
                run++;
                if (run > longest)
                    longest = run;
            }
            else
                run = 0;
        }
        printf("  [HashTable] entries=%d  slots=%d  longest cluster=%d  load factor=%.2f\n",
               count, HASH_SIZE, longest, (double)count / HASH_SIZE);
    }
};

#endif
