<<<<<<< HEAD
// hashTable.h - hash table with linear probing (text key -> number)
=======
// ============================================================================
//  HashTable.h  -  Custom generic Hash Table (separate chaining)
//  Used for: hospital rooms/beds, blood bank, hospital index, symptom rules.
//
//  * Keys are strings, hashed with the djb2 function.
//  * Collisions are resolved by chaining (singly linked list per bucket).
//  * The table doubles in size and re-links its nodes when load factor > 0.75.
//  * The value type V is a template parameter.  Optional requirements:
//        bool V::adjust(int delta)   -> used by updateAvailability()
//        void V::print() const       -> used by displayInventory()
//    (member functions of a class template are only compiled when used)
//
//  Complexity summary (n = stored entries, m = buckets, load factor n/m <= 0.75)
//  -------------------------------------------------------------------------
//  insertResource()    Time O(1) average, O(n) worst (all keys collide), plus
//                      amortised O(1) for rehash                  Space O(1)
//  searchResource()    Time O(1) average, O(n) worst              Space O(1)
//  updateAvailability()Time O(1) average, O(n) worst              Space O(1)
//  updateResource()    Time O(1) average, O(n) worst              Space O(1)
//  removeResource()    Time O(1) average, O(n) worst              Space O(1)
//  displayInventory()  Time O(m + n)                              Space O(1)
//  forEach()           Time O(m + n)                              Space O(1)
//  rehash()            Time O(n)                                  Space O(m)
//  Whole structure     Space O(n + m)
// ============================================================================
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Common.h"

<<<<<<< HEAD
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
=======
template <typename V>
class HashTable {
private:
    struct Node {
        std::string key;
        V           value;
        Node*       next;
        Node(const std::string& k, const V& v) : key(k), value(v), next(nullptr) {}
    };

    Node** buckets;
    int    cap;      // number of buckets
    int    count;    // stored entries

    HashTable(const HashTable&);               // non-copyable
    HashTable& operator=(const HashTable&);

    // djb2 string hash
    static unsigned long hashKey(const std::string& k) {
        unsigned long h = 5381;
        for (size_t i = 0; i < k.size(); i++) h = ((h << 5) + h) + (unsigned char)k[i];
        return h;
    }
    int indexOf(const std::string& k) const { return (int)(hashKey(k) % (unsigned long)cap); }

    // Double the bucket array and re-link every node.  O(n)
    void rehash() {
        int newCap = cap * 2;
        Node** nb = new Node*[newCap]();
        for (int i = 0; i < cap; i++) {
            Node* n = buckets[i];
            while (n) {
                Node* nx = n->next;
                int idx = (int)(hashKey(n->key) % (unsigned long)newCap);
                n->next = nb[idx];
                nb[idx] = n;
                n = nx;
            }
        }
        delete[] buckets;
        buckets = nb;
        cap = newCap;
    }

public:
    explicit HashTable(int initialCap = 16) : buckets(nullptr), cap(initialCap > 1 ? initialCap : 2), count(0) {
        buckets = new Node*[cap]();      // () -> all nullptr
    }
    ~HashTable() {
        for (int i = 0; i < cap; i++) {
            Node* n = buckets[i];
            while (n) { Node* nx = n->next; delete n; n = nx; }
        }
        delete[] buckets;
    }

    int  size() const { return count; }
    int  bucketCount() const { return cap; }
    bool isEmpty() const { return count == 0; }

    // ---- INSERT.  Edge case: duplicate key -> rejected.
    bool insertResource(const std::string& key, const V& value) {
        if (searchResource(key) != nullptr) {
            std::cout << "  [HashTable] DUPLICATE: key '" << key << "' already exists.\n";
            return false;
        }
        if ((count + 1) * 4 > cap * 3) rehash();          // keep load factor <= 0.75
        int idx = indexOf(key);
        Node* n = new Node(key, value);
        n->next = buckets[idx];                            // insert at head of chain
        buckets[idx] = n;
        count++;
        return true;
    }

    // ---- SEARCH.  Returns a pointer to the stored value or nullptr (not found).
    V* searchResource(const std::string& key) const {
        for (Node* n = buckets[indexOf(key)]; n; n = n->next)
            if (n->key == key) return &n->value;
        return nullptr;
    }

    // ---- UPDATE (replace the whole value).  Edge case: key not found.
    bool updateResource(const std::string& key, const V& value) {
        V* v = searchResource(key);
        if (!v) { std::cout << "  [HashTable] NOT FOUND: key '" << key << "'.\n"; return false; }
        *v = value;
        return true;
    }

    // ---- UPDATE AVAILABILITY by +/- delta (beds, blood units ...).
    // Edge cases: key not found, underflow (< 0) or overflow (> total).
    bool updateAvailability(const std::string& key, int delta) {
        V* v = searchResource(key);
        if (!v) { std::cout << "  [HashTable] NOT FOUND: key '" << key << "'.\n"; return false; }
        if (!v->adjust(delta)) {
            std::cout << "  [HashTable] REJECTED: availability of '" << key << "' cannot change by "
                      << (delta > 0 ? "+" : "") << delta << " (underflow/overflow).\n";
            return false;
        }
        return true;
    }

    // ---- DELETE.  Edge case: key not found.
    bool removeResource(const std::string& key) {
        int idx = indexOf(key);
        Node* prev = nullptr;
        for (Node* n = buckets[idx]; n; prev = n, n = n->next) {
            if (n->key == key) {
                if (prev) prev->next = n->next; else buckets[idx] = n->next;
                delete n;
                count--;
                return true;
            }
        }
        std::cout << "  [HashTable] NOT FOUND: key '" << key << "'.\n";
        return false;
    }

    // ---- TRAVERSE with a callback (function pointer + user context).
    void forEach(void (*fn)(const std::string&, V&, void*), void* ctx) const {
        for (int i = 0; i < cap; i++)
            for (Node* n = buckets[i]; n; n = n->next) fn(n->key, n->value, ctx);
    }

    // ---- DISPLAY every entry in bucket order (uses V::print()).
    void displayInventory() const {
        if (count == 0) { std::cout << "  (hash table is empty)\n"; return; }
        for (int i = 0; i < cap; i++)
            for (Node* n = buckets[i]; n; n = n->next) { std::cout << "  "; n->value.print(); }
    }

    // Diagnostics: shows how well the hash function spreads keys.
    void displayStats() const {
        int longest = 0, used = 0;
        for (int i = 0; i < cap; i++) {
            int len = 0;
            for (Node* n = buckets[i]; n; n = n->next) len++;
            if (len) used++;
            if (len > longest) longest = len;
        }
        std::cout << "  [HashTable] entries=" << count << "  buckets=" << cap << "  used buckets=" << used
                  << "  longest chain=" << longest << "  load factor="
                  << std::fixed << std::setprecision(2) << (double)count / cap << "\n";
        std::cout.unsetf(std::ios::fixed);
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
    }
};

#endif
