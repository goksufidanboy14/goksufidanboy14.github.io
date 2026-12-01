/************************************************************
CMP2003 - Data Structures
LAB 8 - Searching and Hashing
------------------------------------------------------------
THIS IS THE ONLY FILE YOU EDIT AND SUBMIT.
 
Build & run (no other files needed):
     make run
or  g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main
 
RULES (the tests check them)
   - every search returns the INDEX of the item, or -1 if the
     item is not in the list
   - comparisons: add 1 EVERY TIME you look at an element of
     the list (list[i], list[mid], list[pos]) to compare it
     with item. Start from 0.
   - insert of a key that is already in the table, or into a
     FULL table: print a message to cerr and change nothing
   - no std::vector, std::map, std::unordered_map, std::find,
     std::binary_search or other STL helpers in your solution
************************************************************/
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;
 
// ##########################################################
//  PART A - SEARCHING
// ##########################################################
 
// ----------------------------------------------------------
// Q1 - Sequential (linear) search  (10 pts)          O(n)
// ----------------------------------------------------------
int seqSearch(const int list[], int length, int item, int& comparisons) {
    comparisons = 0;
    for (int i = 0; i < length; i++) {
        comparisons++;                 // looking at list[i]
        if (list[i] == item)
            return i;
    }
    return -1;
}
 
// ----------------------------------------------------------
// Q2 - Binary search  (15 pts)                     O(log n)
// ----------------------------------------------------------
int binarySearch(const int list[], int length, int item, int& comparisons) {
    comparisons = 0;
    int first = 0;
    int last = length - 1;
    while (first <= last) {
        int mid = (first + last) / 2;
        comparisons++;                 // looking at list[mid]
        if (list[mid] == item)
            return mid;
        else if (list[mid] > item)
            last = mid - 1;
        else
            first = mid + 1;
    }
    return -1;
}
 
// ----------------------------------------------------------
// Q3 - Interpolation search  (15 pts)
// ----------------------------------------------------------
int interpolationSearch(const int list[], int length, int item, int& comparisons) {
    comparisons = 0;
    int low = 0;
    int high = length - 1;
    while (low <= high && item >= list[low] && item <= list[high]) {
        int pos;
        if (list[low] == list[high]) {
            pos = low;                 // avoid division by 0
        } else {
            // long long: the product can overflow int
            pos = low + (int)(((long long)(item - list[low]) * (high - low))
                              / ((long long)list[high] - list[low]));
        }
        comparisons++;                 // looking at list[pos]
        if (list[pos] == item)
            return pos;
        else if (list[pos] < item)
            low = pos + 1;
        else
            high = pos - 1;
    }
    return -1;
}
 
 
// ##########################################################
//  PART B - HASHING
// ##########################################################
 
const int EMPTY = -1;
 
// ==========================================================
//  hashTable - linear probing
// ==========================================================
class hashTable {
public:
    hashTable(int size = 13);
    ~hashTable();
    hashTable(const hashTable&) = delete;              // copying is not part of this lab
    hashTable& operator=(const hashTable&) = delete;
 
    int  hashFunction(int key) const { return key % HTSize; }   // given
    int  size() const { return length; }                         // given
    bool isFull() const { return length == HTSize; }             // given
    void print() const;                                          // given
 
    void insert(int key);           // Q4
    int  search(int key) const;     // Q5  (index of key, or -1)
 
protected:
    int  HTSize;     // number of slots
    int  length;     // number of keys stored
    int* table;      // table[i] == EMPTY (-1) means slot i is free
};
 
// ---------- given ----------
hashTable::hashTable(int size) {
    HTSize = (size > 0) ? size : 13;
    length = 0;
    table = new int[HTSize];
    for (int i = 0; i < HTSize; i++)
        table[i] = EMPTY;
}
hashTable::~hashTable() { delete[] table; }
void hashTable::print() const {
    for (int i = 0; i < HTSize; i++) {
        cout << "[" << i << "] ";
        if (table[i] == EMPTY) cout << "-";
        else cout << table[i];
        cout << "   ";
    }
    cout << endl;
}
 
// ----------------------------------------------------------
// Q4 - insert with linear probing  (20 pts)
// ----------------------------------------------------------
void hashTable::insert(int key) {
    if (isFull()) {
        cerr << "Error: hash table is full, cannot insert " << key << endl;
        return;
    }
    int index = hashFunction(key);
    while (table[index] != EMPTY) {
        if (table[index] == key) {
            cerr << "Error: duplicate key " << key << endl;
            return;
        }
        index = (index + 1) % HTSize;  // wraps around to 0
    }
    table[index] = key;
    length++;
}
 
// ----------------------------------------------------------
// Q5 - search with linear probing  (15 pts)
// ----------------------------------------------------------
int hashTable::search(int key) const {
    int index = hashFunction(key);
    for (int looked = 0; looked < HTSize; looked++) {   // at most HTSize slots
        if (table[index] == EMPTY)
            return -1;
        if (table[index] == key)
            return index;
        index = (index + 1) % HTSize;
    }
    return -1;
}
 
// ==========================================================
//  chainHashTable - chaining
// ==========================================================
struct nodeType {
    int info;
    nodeType* link;
};
 
class chainHashTable {
public:
    chainHashTable(int size = 7);
    ~chainHashTable();
    chainHashTable(const chainHashTable&) = delete;
    chainHashTable& operator=(const chainHashTable&) = delete;
 
    int  hashFunction(int key) const { return key % HTSize; }   // given
    int  size() const { return length; }                         // given
    void print() const;                                          // given
 
    void insert(int key);           // Q6
    bool search(int key) const;     // Q7
 
protected:
    int        HTSize;   // number of lists
    int        length;   // number of keys stored
    nodeType** table;    // table[i] = first node of list i (nullptr: empty list)
};
 
// ---------- given ----------
chainHashTable::chainHashTable(int size) {
    HTSize = (size > 0) ? size : 7;
    length = 0;
    table = new nodeType*[HTSize];
    for (int i = 0; i < HTSize; i++)
        table[i] = nullptr;
}
chainHashTable::~chainHashTable() {
    for (int i = 0; i < HTSize; i++) {
        nodeType* current = table[i];
        while (current != nullptr) {
            nodeType* temp = current;
            current = current->link;
            delete temp;
        }
    }
    delete[] table;
}
void chainHashTable::print() const {
    for (int i = 0; i < HTSize; i++) {
        cout << "[" << i << "]: ";
        for (nodeType* p = table[i]; p != nullptr; p = p->link)
            cout << p->info << " -> ";
        cout << "nullptr" << endl;
    }
}
 
// ----------------------------------------------------------
// Q6 - insert with chaining  (15 pts)
// ----------------------------------------------------------
void chainHashTable::insert(int key) {
    int index = hashFunction(key);
    for (nodeType* p = table[index]; p != nullptr; p = p->link) {
        if (p->info == key) {
            cerr << "Error: duplicate key " << key << endl;
            return;
        }
    }
    nodeType* newNode = new nodeType;
    newNode->info = key;
    newNode->link = table[index];      // new node goes to the FRONT
    table[index] = newNode;
    length++;
}
 
// ----------------------------------------------------------
// Q7 - search with chaining  (10 pts)
// ----------------------------------------------------------
bool chainHashTable::search(int key) const {
    for (nodeType* p = table[hashFunction(key)]; p != nullptr; p = p->link) {
        if (p->info == key)
            return true;
    }
    return false;
}
 
 
// ==========================================================
// EXAMPLE MAIN - try your functions here, add your own tests!
// (the tests compile this file without this main)
// ==========================================================
#ifndef AUTOGRADING
int main() {
    cout << "=== Q1-Q3: searching a sorted list of 1000 numbers ===" << endl;
    const int N = 1000;
    int list[N];
    for (int i = 0; i < N; i++)
        list[i] = 3 * i;                       // 0, 3, 6, ..., 2997
    int targets[] = { 2997, 1500, 1501 };      // last item, middle item, missing
    for (int item : targets) {
        cout << "search " << item << ":" << endl;
        int c = 0;
        try {
            int idx = seqSearch(list, N, item, c);
            cout << "  sequential    -> index " << idx << ", " << c << " comparisons" << endl;
        } catch (const exception& e) { cout << "  " << e.what() << endl; }
        try {
            int idx = binarySearch(list, N, item, c);
            cout << "  binary        -> index " << idx << ", " << c << " comparisons" << endl;
        } catch (const exception& e) { cout << "  " << e.what() << endl; }
        try {
            int idx = interpolationSearch(list, N, item, c);
            cout << "  interpolation -> index " << idx << ", " << c << " comparisons" << endl;
        } catch (const exception& e) { cout << "  " << e.what() << endl; }
    }
 
    cout << "\n=== Q4-Q5: linear probing (HTSize = 13) ===" << endl;
    try {
        hashTable ht(13);
        int keys[] = { 18, 41, 22, 44, 59, 32, 31, 73 };
        for (int k : keys) {
            ht.insert(k);
            cout << "insert " << k << " (hash " << ht.hashFunction(k) << ")" << endl;
        }
        ht.print();
        cout << "search 31 -> index " << ht.search(31) << endl;     // 10
        cout << "search 99 -> index " << ht.search(99) << endl;     // -1
    } catch (const exception& e) {
        cout << e.what() << endl;
    }
 
    cout << "\n=== Q6-Q7: chaining (HTSize = 7) ===" << endl;
    try {
        chainHashTable ch(7);
        int keys[] = { 50, 700, 76, 85, 92, 73, 101 };
        for (int k : keys)
            ch.insert(k);
        ch.print();
        cout << "search 85 -> " << (ch.search(85) ? "true" : "false") << endl;
        cout << "search 99 -> " << (ch.search(99) ? "true" : "false") << endl;
    } catch (const exception& e) {
        cout << e.what() << endl;
    }
 
    cout << "\n=== DONE ===  (push to GitHub to see your score)" << endl;
    return 0;
}
#endif
