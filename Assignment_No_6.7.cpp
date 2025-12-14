#include <iostream>
#include <string>
using namespace std;

#define SIZE 10

struct Faculty {
    int id;
    string name;
    string dept;
    int chain;          // For linking chain indexes
    bool occupied;
};

class HashTable {
    Faculty table[SIZE];

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) {
            table[i].occupied = false;
            table[i].chain = -1;
        }
    }

    int hashFunction(int key) {
        return key % SIZE;
    }

    // Insert using chaining with replacement
    void insertRecord(int id, string name, string dept) {
        int index = hashFunction(id);

        // If slot empty, insert directly
        if (!table[index].occupied) {
            table[index] = {id, name, dept, -1, true};
            cout << "\nInserted at index: " << index << endl;
            return;
        }

        // Collision occurs
        // Check whether the existing element belongs to this position or not
        int existingIndex = hashFunction(table[index].id);

        // Replacement case: existing record does not belong here
        if (existingIndex != index) {
            cout << "\nCollision handled using REPLACEMENT.\n";

            // Move old record to a new free spot
            int newPos = findFreeIndex();
            table[newPos] = table[index];  // Copy record
            updateChainOnReplacement(index, newPos);

            // Insert new record in the correct position
            table[index] = {id, name, dept, -1, true};
            return;
        }

        // Otherwise, linear probing finds free space and links chain
        int newPos = findFreeIndex();
        table[newPos] = {id, name, dept, -1, true};

        int start = index;
        while (table[start].chain != -1)
            start = table[start].chain;

        table[start].chain = newPos;

        cout << "\nCollision resolved using chaining (no replacement).\nInserted at index: " << newPos << endl;
    }

    // Find next free position
    int findFreeIndex() {
        for (int i = 0; i < SIZE; i++) {
            if (!table[i].occupied)
                return i;
        }
        cout << "Hash Table Full!" << endl;
        return -1;
    }

    // Update chain after replacement
    void updateChainOnReplacement(int oldPos, int newPos) {
        for (int i = 0; i < SIZE; i++) {
            if (table[i].chain == oldPos) {
                table[i].chain = newPos;
                return;
            }
        }
    }

    // Search
    void searchRecord(int id) {
        int index = hashFunction(id);

        while (index != -1) {
            if (table[index].id == id && table[index].occupied) {
                cout << "\nRecord Found:\n";
                cout << "ID: " << table[index].id 
                     << "\nName: " << table[index].name 
                     << "\nDepartment: " << table[index].dept << endl;
                return;
            }
            index = table[index].chain;
        }
        cout << "\nRecord NOT FOUND!\n";
    }

    // Display
    void display() {
        cout << "\n----- FACULTY HASH TABLE -----\n";
        cout << "Index\tID\tName\tDept\tChain\n";
        for (int i = 0; i < SIZE; i++) {
            if (table[i].occupied)
                cout << i << "\t" << table[i].id << "\t" << table[i].name 
                     << "\t" << table[i].dept << "\t" << table[i].chain << endl;
            else
                cout << i << "\t----\t----\t----\t----\n";
        }
    }
};

int main() {
    HashTable ht;
    int choice, id;
    string name, dept;

    while (true) {
        cout << "\n--- FACULTY DATABASE SYSTEM ---\n";
        cout << "1. Insert Record\n2. Search Record\n3. Display Table\n4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 4) break;

        switch (choice) {
            case 1:
                cout << "Enter Faculty ID: ";
                cin >> id;
                cout << "Enter Name: ";
                cin >> ws;
                getline(cin, name);
                cout << "Enter Department: ";
                getline(cin, dept);
                ht.insertRecord(id, name, dept);
                break;

            case 2:
                cout << "Enter ID to search: ";
                cin >> id;
                ht.searchRecord(id);
                break;

            case 3:
                ht.display();
                break;

            default:
                cout << "Invalid choice!\n";
        }
    }
    return 0;
}