#include <iostream>
#include <string>
using namespace std;

#define SIZE 10   // Size of Hash Table

struct Faculty {
    int id;
    string name;
    string dept;
    int chain;    // To link next node in chain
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

    int hashFunction(int id) {
        return id % SIZE;
    }

    // Insert record using linear probing with chaining without replacement
    void insertRecord(int id, string name, string dept) {
        int index = hashFunction(id);

        // If slot is empty, insert directly
        if (!table[index].occupied) {
            table[index] = {id, name, dept, -1, true};
            cout << "\nInserted at index " << index << endl;
            return;
        }

        // If collision, find empty location by linear probing
        int newIndex = index;
        do {
            newIndex = (newIndex + 1) % SIZE;
            if (!table[newIndex].occupied) break;
        } while (newIndex != index);

        if (table[newIndex].occupied) {
            cout << "\nHash Table is Full! Cannot Insert.\n";
            return;
        }

        // Insert at free space
        table[newIndex] = {id, name, dept, -1, true};

        // Add chaining link
        int start = index;
        while (table[start].chain != -1) start = table[start].chain;
        table[start].chain = newIndex;

        cout << "\nCollision handled: Inserted at index " << newIndex << endl;
    }

    // Search for a record
    void searchRecord(int id) {
        int index = hashFunction(id);

        while (index != -1) {
            if (table[index].occupied && table[index].id == id) {
                cout << "\nRecord Found:\n";
                cout << "ID: " << table[index].id << "\nName: " << table[index].name
                     << "\nDepartment: " << table[index].dept << endl;
                return;
            }
            index = table[index].chain;
        }
        cout << "\nRecord NOT FOUND!\n";
    }

    // Display table
    void display() {
        cout << "\n----- FACULTY HASH TABLE -----\n";
        cout << "Index\tID\tName\tDept\tChain\n";
        for (int i = 0; i < SIZE; i++) {
            if (table[i].occupied)
                cout << i << "\t" << table[i].id << "\t" 
                     << table[i].name << "\t" << table[i].dept 
                     << "\t" << table[i].chain << endl;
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
        cout << "\n--- FACULTY DATABASE MENU ---\n";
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
            cout << "Invalid Choice!\n";
        }
    }
    return 0;
}