
#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <random>
#include <set>
#include <cctype>
#include <sstream>

using namespace std;

// ==========================================
// TASK 1: HASH TABLE USING SEPARATE CHAINING
// ==========================================

class ChainingHashTable {
private:
    vector<list<pair<int, string>>> table;
    int capacity;

    int hashFunction(int key) {
        return (key % capacity + capacity) % capacity;
    }

public:
    ChainingHashTable(int size) {
        capacity = size;
        table.resize(capacity);
    }

    void insert(int id, string name) {
        int index = hashFunction(id);

        for (auto &student : table[index]) {
            if (student.first == id) {
                student.second = name;
                cout << "Student updated successfully.\n";
                return;
            }
        }

        table[index].push_back({id, name});
        cout << "Student inserted successfully.\n";
    }

    void search(int id) {
        int index = hashFunction(id);

        for (auto student : table[index]) {
            if (student.first == id) {
                cout << "Found: " << student.second
                     << " (ID: " << student.first << ")\n";
                return;
            }
        }

        cout << "Student not found.\n";
    }

    void remove(int id) {
        int index = hashFunction(id);

        for (auto it = table[index].begin();
             it != table[index].end(); ++it) {

            if (it->first == id) {
                table[index].erase(it);
                cout << "Student deleted successfully.\n";
                return;
            }
        }

        cout << "Student not found.\n";
    }

    void display() {
        cout << "\n--- Student Hash Table ---\n";

        for (int i = 0; i < capacity; i++) {
            cout << i << " -> ";

            for (auto student : table[i]) {
                cout << "[" << student.first
                     << ", " << student.second << "] -> ";
            }

            cout << "NULL\n";
        }
    }
};

// ==========================================
// TASK 2: LINEAR PROBING WITH TOMBSTONES
// ==========================================

struct Stats {
    int collisions = 0;
    int probes = 0;
};

class LinearProbingHashTable {
private:
    enum State { EMPTY, OCCUPIED, DELETED };

    struct Entry {
        int key = 0;
        string value;
        State state = EMPTY;
    };

    vector<Entry> table;
    int capacity;

    int hashFunction(int key) {
        return (key % capacity + capacity) % capacity;
    }

public:
    LinearProbingHashTable(int size) {
        capacity = size;
        table.resize(capacity);
    }

    bool insert(int key, string value, Stats* stats = nullptr) {
        int index = hashFunction(key);
        int firstDeleted = -1;

        for (int i = 0; i < capacity; i++) {
            int current = (index + i) % capacity;

            if (stats != nullptr)
                stats->probes++;

            if (table[current].state == OCCUPIED) {
                if (table[current].key == key) {
                    table[current].value = value;
                    return true;
                }

                if (stats != nullptr)
                    stats->collisions++;
            }
            else if (table[current].state == DELETED) {
                if (firstDeleted == -1)
                    firstDeleted = current;
            }
            else {
                int target = (firstDeleted != -1)
                             ? firstDeleted : current;

                table[target].key = key;
                table[target].value = value;
                table[target].state = OCCUPIED;
                return true;
            }
        }

        if (firstDeleted != -1) {
            table[firstDeleted].key = key;
            table[firstDeleted].value = value;
            table[firstDeleted].state = OCCUPIED;
            return true;
        }

        return false;
    }

    bool search(int key) {
        int index = hashFunction(key);

        for (int i = 0; i < capacity; i++) {
            int current = (index + i) % capacity;

            if (table[current].state == EMPTY)
                return false;

            if (table[current].state == OCCUPIED &&
                table[current].key == key) {
                cout << "Found: " << table[current].value << "\n";
                return true;
            }
        }

        return false;
    }

    bool remove(int key) {
        int index = hashFunction(key);

        for (int i = 0; i < capacity; i++) {
            int current = (index + i) % capacity;

            if (table[current].state == EMPTY)
                return false;

            if (table[current].state == OCCUPIED &&
                table[current].key == key) {

                table[current].state = DELETED;
                cout << "Deleted using tombstone.\n";
                return true;
            }
        }

        return false;
    }

    void display() {
        cout << "\n--- Linear Probing Table ---\n";

        for (int i = 0; i < capacity; i++) {
            cout << i << " -> ";

            if (table[i].state == OCCUPIED)
                cout << table[i].key << " : " << table[i].value;
            else if (table[i].state == DELETED)
                cout << "DELETED (TOMBSTONE)";
            else
                cout << "EMPTY";

            cout << "\n";
        }
    }
};

// ==========================================
// TASK 3: COLLISION AND PROBE ANALYSIS
// ==========================================

void performanceAnalysis() {
    const int TABLE_SIZE = 1009; // Prime number
    double loadFactors[] = {0.5, 0.7, 0.9};

    mt19937 generator(42);
    uniform_int_distribution<int> distribution(100000, 999999);

    set<int> uniqueKeys;

    while (uniqueKeys.size() < 908) {
        uniqueKeys.insert(distribution(generator));
    }

    vector<int> keys(uniqueKeys.begin(), uniqueKeys.end());

    cout << "\n--- PERFORMANCE ANALYSIS ---\n";
    cout << "Table Size: " << TABLE_SIZE << "\n\n";

    for (double loadFactor : loadFactors) {
        LinearProbingHashTable ht(TABLE_SIZE);
        Stats stats;

        int numberOfKeys = static_cast<int>(
            loadFactor * TABLE_SIZE
        );

        for (int i = 0; i < numberOfKeys; i++) {
            ht.insert(keys[i], "Data", &stats);
        }

        double averageProbes =
            static_cast<double>(stats.probes) / numberOfKeys;

        cout << "Load Factor: " << loadFactor << "\n";
        cout << "Inserted Keys: " << numberOfKeys << "\n";
        cout << "Collisions: " << stats.collisions << "\n";
        cout << "Total Probes: " << stats.probes << "\n";
        cout << "Average Probes: " << averageProbes << "\n";
        cout << "-----------------------------\n";
    }
}

// ==========================================
// TASK 4: WORD FREQUENCY USING UNORDERED_MAP
// ==========================================

void wordFrequency() {
    string text =
        "data structures and algorithms are important "
        "data structures help organize data "
        "algorithms process data efficiently "
        "data structures and algorithms";

    unordered_map<string, int> frequency;

    stringstream ss(text);
    string word;

    while (ss >> word) {
        string cleanWord = "";

        for (char ch : word) {
            if (isalpha(static_cast<unsigned char>(ch))) {
                cleanWord += static_cast<char>(
                    tolower(static_cast<unsigned char>(ch))
                );
            }
        }

        if (!cleanWord.empty())
            frequency[cleanWord]++;
    }

    vector<pair<string, int>> words(
        frequency.begin(), frequency.end()
    );

    sort(words.begin(), words.end(),
         [](const auto& a, const auto& b) {
             if (a.second != b.second)
                 return a.second > b.second;

             return a.first < b.first;
         });

    cout << "\n--- TOP 10 FREQUENT WORDS ---\n";

    int count = 0;

    for (auto item : words) {
        if (count == 10)
            break;

        cout << item.first << " : "
             << item.second << " times\n";

        count++;
    }
}

// ==========================================
// MAIN FUNCTION
// ==========================================

int main() {

    cout << "================================\n";
    cout << "       DSA LAB 06 - HASHING\n";
    cout << "================================\n";

    // TASK 1
    cout << "\nTASK 1: SEPARATE CHAINING\n";

    ChainingHashTable students(7);

    students.insert(101, "Ali");
    students.insert(108, "Sara");
    students.insert(115, "Ahmed");
    students.insert(102, "Ayesha");

    students.display();

    students.search(108);
    students.remove(101);
    students.display();

    // TASK 2
    cout << "\nTASK 2: LINEAR PROBING\n";

    LinearProbingHashTable linearTable(7);

    linearTable.insert(10, "Ali");
    linearTable.insert(17, "Sara");
    linearTable.insert(24, "Ahmed");

    linearTable.display();

    linearTable.search(17);
    linearTable.remove(17);

    cout << "\nAfter deletion:\n";
    linearTable.display();

    linearTable.insert(31, "Ayesha");

    cout << "\nAfter inserting new student:\n";
    linearTable.display();

    // TASK 3
    cout << "\nTASK 3: PERFORMANCE ANALYSIS\n";
    performanceAnalysis();

    // TASK 4
    cout << "\nTASK 4: WORD FREQUENCY\n";
    wordFrequency();

    // PRIME NUMBER EXPLANATION
    cout << "\nWHY USE PRIME TABLE SIZE?\n";
    cout << "Prime table sizes help distribute keys more evenly.\n";
    cout << "They reduce repeated collision patterns in hashing.\n";

    cout << " \n";
    return 0;
}
