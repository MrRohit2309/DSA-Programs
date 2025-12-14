#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

enum SlotState { EMPTY, OCCUPIED, DELETED };

struct Student {
    int rollNo;
    string name;
    string branch;
    double cgpa;
    bool placed;
    string company;
    double packageOffered;
};

class PlacementHashTable {
    vector<Student> table;
    vector<SlotState> state;
    int capacity;
    int count;          // number of OCCUPIED records

    // ---------- PRIME UTILS ----------
    bool isPrime(int n) {
        if (n <= 1) return false;
        if (n <= 3) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;
        for (int i = 5; i * i <= n; i += 6)
            if (n % i == 0 || n % (i + 2) == 0)
                return false;
        return true;
    }

    int nextPrime(int n) {
        while (!isPrime(n)) n++;
        return n;
    }

    // ---------- HASH FUNCTIONS ----------
    int hash1(int key) const {
        return key % capacity;
    }

    int hash2(int key) const {
        // second hash must be non-zero and relatively prime to capacity
        return 1 + (key % (capacity - 1));
    }

    double loadFactor() const {
        return (double)count / (double)capacity;
    }

    // ---------- REHASH WHEN LOAD TOO HIGH ----------
    void rehash() {
        int oldCapacity = capacity;
        vector<Student> oldTable = table;
        vector<SlotState> oldState = state;

        capacity = nextPrime(capacity * 2);
        table.assign(capacity, Student());
        state.assign(capacity, EMPTY);
        count = 0;

        for (int i = 0; i < oldCapacity; i++) {
            if (oldState[i] == OCCUPIED) {
                insertInternal(oldTable[i]);
            }
        }
        cout << "\n[Rehashing done] New table size: " << capacity << endl;
    }

    // ---------- INTERNAL INSERT (USED BY REHASH & PUBLIC INSERT) ----------
    void insertInternal(const Student &s) {
        int key = s.rollNo;
        int h1 = hash1(key);
        int h2 = hash2(key);

        int index = h1;
        int firstDeleted = -1;

        for (int i = 0; i < capacity; i++) {
            if (state[index] == OCCUPIED && table[index].rollNo == key) {
                // update existing
                table[index] = s;
                return;
            }
            if (state[index] == DELETED && firstDeleted == -1) {
                firstDeleted = index;
            }
            if (state[index] == EMPTY) break;
            index = (h1 + i * h2) % capacity;
        }

        if (firstDeleted != -1) {
            table[firstDeleted] = s;
            state[firstDeleted] = OCCUPIED;
        } else {
            // find an actual empty slot
            index = h1;
            for (int i = 0; i < capacity; i++) {
                if (state[index] == EMPTY || state[index] == DELETED) {
                    table[index] = s;
                    state[index] = OCCUPIED;
                    break;
                }
                index = (h1 + i * h2) % capacity;
            }
        }
        count++;
    }

public:
    PlacementHashTable(int initialSize = 11) {
        capacity = nextPrime(initialSize);
        table.assign(capacity, Student());
        state.assign(capacity, EMPTY);
        count = 0;
    }

    // ---------- PUBLIC INSERT / ADD OR UPDATE ----------
    void insertOrUpdate() {
        Student s;
        cout << "Enter Roll No: ";
        cin >> s.rollNo;
        cout << "Enter Name: ";
        cin >> ws;
        getline(cin, s.name);
        cout << "Enter Branch: ";
        getline(cin, s.branch);
        cout << "Enter CGPA: ";
        cin >> s.cgpa;
        s.placed = false;
        s.company = "N/A";
        s.packageOffered = 0.0;

        // if exists, update basic info
        int idx = findIndex(s.rollNo);
        if (idx != -1) {
            table[idx].name = s.name;
            table[idx].branch = s.branch;
            table[idx].cgpa = s.cgpa;
            cout << "[Updated existing student record]\n";
            return;
        }

        if (loadFactor() > 0.7) {
            rehash();
        }
        insertInternal(s);
        cout << "[New student record inserted]\n";
    }

    // ---------- FIND INDEX ----------
    int findIndex(int rollNo) const {
        int key = rollNo;
        int h1 = hash1(key);
        int h2 = hash2(key);

        int index = h1;
        for (int i = 0; i < capacity; i++) {
            if (state[index] == EMPTY) {
                return -1; // not found
            }
            if (state[index] == OCCUPIED && table[index].rollNo == rollNo) {
                return index;
            }
            index = (h1 + i * h2) % capacity;
        }
        return -1;
    }

    // ---------- SEARCH ----------
    void searchStudent() const {
        int roll;
        cout << "Enter Roll No to search: ";
        cin >> roll;

        int idx = findIndex(roll);
        if (idx == -1) {
            cout << "Record NOT found.\n";
            return;
        }
        const Student &s = table[idx];
        cout << "\n--- Student Details ---\n";
        cout << "Roll No: " << s.rollNo << "\nName: " << s.name
             << "\nBranch: " << s.branch << "\nCGPA: " << s.cgpa
             << "\nPlaced: " << (s.placed ? "Yes" : "No")
             << "\nCompany: " << s.company
             << "\nPackage: " << (s.placed ? to_string(s.packageOffered) : "N/A")
             << "\n------------------------\n";
    }

    // ---------- MARK AS PLACED / UPDATE PLACEMENT ----------
    void updatePlacement() {
        int roll;
        cout << "Enter Roll No to update placement: ";
        cin >> roll;

        int idx = findIndex(roll);
        if (idx == -1) {
            cout << "Record NOT found.\n";
            return;
        }
        cout << "Enter Company Name: ";
        cin >> ws;
        getline(cin, table[idx].company);
        cout << "Enter Package Offered (in LPA): ";
        cin >> table[idx].packageOffered;
        table[idx].placed = true;
        cout << "[Placement details updated]\n";
    }

    // ---------- DELETE ----------
    void deleteStudent() {
        int roll;
        cout << "Enter Roll No to delete: ";
        cin >> roll;

        int idx = findIndex(roll);
        if (idx == -1) {
            cout << "Record NOT found. Cannot delete.\n";
            return;
        }

        state[idx] = DELETED;
        cout << "[Record deleted logically (tombstone)]\n";
        // Note: keeping tombstone to preserve probe sequences.
        count--;
    }

    // ---------- DISPLAY ALL ----------
    void displayAll() const {
        cout << "\n--- Placement Hash Table ---\n";
        cout << left << setw(6) << "Idx"
             << setw(8) << "Roll"
             << setw(15) << "Name"
             << setw(10) << "Branch"
             << setw(6) << "CGPA"
             << setw(8) << "Placed"
             << setw(12) << "Company"
             << setw(8) << "Package" << "\n";

        for (int i = 0; i < capacity; i++) {
            if (state[i] == OCCUPIED) {
                const Student &s = table[i];
                cout << left << setw(6) << i
                     << setw(8) << s.rollNo
                     << setw(15) << s.name
                     << setw(10) << s.branch
                     << setw(6) << s.cgpa
                     << setw(8) << (s.placed ? "Yes" : "No")
                     << setw(12) << (s.placed ? s.company : "N/A")
                     << setw(8) << (s.placed ? to_string(s.packageOffered) : "-")
                     << "\n";
            } else {
                cout << left << setw(6) << i
                     << setw(8) << "-"
                     << setw(15) << "-"
                     << setw(10) << "-"
                     << setw(6) << "-"
                     << setw(8) << "-"
                     << setw(12) << "-"
                     << setw(8) << "-"
                     << "\n";
            }
        }
    }

    // ---------- STATS ----------
    void showStats() const {
        int placedCount = 0;
        for (int i = 0; i < capacity; i++) {
            if (state[i] == OCCUPIED && table[i].placed) placedCount++;
        }
        cout << "\n--- Portal Stats ---\n";
        cout << "Table capacity      : " << capacity << "\n";
        cout << "Active students     : " << count << "\n";
        cout << "Placed students     : " << placedCount << "\n";
        cout << "Unplaced students   : " << (count - placedCount) << "\n";
        cout << "Current load factor : " << loadFactor() << "\n";
        cout << "----------------------\n";
    }
};

int main() {
    PlacementHashTable portal;

    int choice;
    do {
        cout << "\n=== SMART COLLEGE PLACEMENT PORTAL ===\n";
        cout << "1. Add / Update Student Record\n";
        cout << "2. Search Student by Roll No\n";
        cout << "3. Update Placement (Company & Package)\n";
        cout << "4. Delete Student Record\n";
        cout << "5. Display All Records\n";
        cout << "6. Show Portal Stats\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            portal.insertOrUpdate();
            break;
        case 2:
            portal.searchStudent();
            break;
        case 3:
            portal.updatePlacement();
            break;
        case 4:
            portal.deleteStudent();
            break;
        case 5:
            portal.displayAll();
            break;
        case 6:
            portal.showStats();
            break;
        case 0:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 0);

    return 0;
}