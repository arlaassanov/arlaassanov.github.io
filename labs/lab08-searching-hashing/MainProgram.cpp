#include <iostream>
using namespace std;

int seqSearch(const int list[], int length, int item, int& comparisons) {
    comparisons = 0;

    for (int i = 0; i < length; i++) {
        comparisons++;

        if (list[i] == item)
            return i;
    }

    return -1;
}

int binarySearch(const int list[], int length, int item, int& comparisons) {
    comparisons = 0;

    int first = 0;
    int last = length - 1;

    while (first <= last) {
        int mid = (first + last) / 2;
        comparisons++;

        if (list[mid] == item)
            return mid;

        if (list[mid] > item)
            last = mid - 1;
        else
            first = mid + 1;
    }

    return -1;
}

int interpolationSearch(const int list[], int length, int item, int& comparisons) {
    comparisons = 0;

    int low = 0;
    int high = length - 1;

    while (low <= high && list[low] <= item && item <= list[high]) {
        int pos;

        if (list[low] == list[high])
            pos = low;
        else
            pos = low + (int)((long long)(item - list[low]) * (high - low) /
                    (list[high] - list[low]));

        comparisons++;

        if (list[pos] == item)
            return pos;

        if (list[pos] < item)
            low = pos + 1;
        else
            high = pos - 1;
    }

    return -1;
}

const int EMPTY = -1;

class hashTable {
public:
    hashTable(int size = 13);
    ~hashTable();

    hashTable(const hashTable&) = delete;
    hashTable& operator=(const hashTable&) = delete;

    int hashFunction(int key) const {
        return key % HTSize;
    }

    int size() const {
        return length;
    }

    bool isFull() const {
        return length == HTSize;
    }

    void print() const;
    void insert(int key);
    int search(int key) const;

protected:
    int HTSize;
    int length;
    int* table;
};

hashTable::hashTable(int size) {
    HTSize = (size > 0) ? size : 13;
    length = 0;

    table = new int[HTSize];

    for (int i = 0; i < HTSize; i++)
        table[i] = EMPTY;
}

hashTable::~hashTable() {
    delete[] table;
}

void hashTable::print() const {
    for (int i = 0; i < HTSize; i++) {
        cout << "[" << i << "] ";

        if (table[i] == EMPTY)
            cout << "-";
        else
            cout << table[i];

        cout << " ";
    }

    cout << endl;
}

void hashTable::insert(int key) {
    if (isFull()) {
        cerr << "Error: table is full" << endl;
        return;
    }

    int index = hashFunction(key);

    while (table[index] != EMPTY) {
        if (table[index] == key) {
            cerr << "Error: key already exists" << endl;
            return;
        }

        index = (index + 1) % HTSize;
    }

    table[index] = key;
    length++;
}

int hashTable::search(int key) const {
    int index = hashFunction(key);

    for (int i = 0; i < HTSize; i++) {
        if (table[index] == EMPTY)
            return -1;

        if (table[index] == key)
            return index;

        index = (index + 1) % HTSize;
    }

    return -1;
}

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

    int hashFunction(int key) const {
        return key % HTSize;
    }

    int size() const {
        return length;
    }

    void print() const;
    void insert(int key);
    bool search(int key) const;

protected:
    int HTSize;
    int length;
    nodeType** table;
};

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

        nodeType* p = table[i];

        while (p != nullptr) {
            cout << p->info << " -> ";
            p = p->link;
        }

        cout << "nullptr" << endl;
    }
}

void chainHashTable::insert(int key) {
    int index = hashFunction(key);

    nodeType* p = table[index];

    while (p != nullptr) {
        if (p->info == key) {
            cerr << "Error: key already exists" << endl;
            return;
        }

        p = p->link;
    }

    nodeType* newNode = new nodeType;
    newNode->info = key;
    newNode->link = table[index];

    table[index] = newNode;
    length++;
}

bool chainHashTable::search(int key) const {
    int index = hashFunction(key);

    nodeType* p = table[index];

    while (p != nullptr) {
        if (p->info == key)
            return true;

        p = p->link;
    }

    return false;
}

#ifndef AUTOGRADING
int main() {
    const int N = 1000;
    int list[N];

    for (int i = 0; i < N; i++)
        list[i] = 3 * i;

    int targets[] = {2997, 1500, 1501};
    int c;

    cout << "Searching:" << endl;

    for (int item : targets) {
        cout << "Item: " << item << endl;

        int index = seqSearch(list, N, item, c);
        cout << "Sequential: " << index << ", comparisons: " << c << endl;

        index = binarySearch(list, N, item, c);
        cout << "Binary: " << index << ", comparisons: " << c << endl;

        index = interpolationSearch(list, N, item, c);
        cout << "Interpolation: " << index << ", comparisons: " << c << endl;
    }

    cout << endl << "Linear probing:" << endl;

    hashTable ht(13);

    int keys[] = {18, 41, 22, 44, 59, 32, 31, 73};

    for (int k : keys)
        ht.insert(k);

    ht.print();

    cout << "Search 31: " << ht.search(31) << endl;
    cout << "Search 99: " << ht.search(99) << endl;

    cout << endl << "Chaining:" << endl;

    chainHashTable ch(7);

    int keys2[] = {50, 700, 76, 85, 92, 73, 101};

    for (int k : keys2)
        ch.insert(k);

    ch.print();

    cout << "Search 85: " << ch.search(85) << endl;
    cout << "Search 99: " << ch.search(99) << endl;

    return 0;
}
#endif
