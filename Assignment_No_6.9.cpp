#include <iostream>
#include <string>
using namespace std;

#define SIZE 10   // size of hash table

struct Student {
    int rollNo;
    string name;
    string dept;
    bool occupied;
};

class HashTable {
    Student table[SIZE];

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) {
            table[i].occupied = false;
        }
    }

    // Hash Function (MOD)
    int hashFunction(int key) {
        return key % SIZE;
    }

    // Insert Student Record
    void insertRecord(int rollNo, string name, string dept) {
        int index = hashFunction(rollNo);

        if (!table[index].occupied) {
            table[index] = {rollNo, name, dept, true};
            cout << "Record inserted at index " << index << endl;
            return;
        }

        // Collision Handling (Linear Probing)
        cout << "Collision occurred, using linear probing...\n";
        int start = index;
        do {
            index = (index + 1) % SIZE;
            if (!table[index].occupied) {
                table[index] = {rollNo, name, dept, true};
                cout << "Record inserted at index " << index << endl;
                return;
            }
        } while (index != start);

        cout << "Hash Table Full! Cannot insert record.\n";
    }

    // Search Student Record
    void searchRecord(int rollNo) {
        int index = hashFunction(rollNo);
        int start = index;

        while (table[index].occupied) {
            if (table[index].rollNo == rollNo) {
                cout << "\nRecord Found:\n";
                cout << "Roll No: " << table[index].rollNo
                     << "\nName: " << table[index].name
                     << "\nDepartment: " << table[index].dept << endl;
                return;
            }
            index = (index + 1) % SIZE;
            if (index == start) break;
        }
        cout << "\nRecord NOT FOUND!\n";
    }

    // Delete Student Record
    void deleteRecord(int rollNo) {
        int index = hashFunction(rollNo);
        int start = index;

        while (table[index].occupied) {
            if (table[index].rollNo == rollNo) {
                table[index].occupied = false;
                cout << "Record deleted successfully.\n";
                return;
            }
            index = (index + 1) % SIZE;
            if (index == start) break;
        }
        cout << "\nRecord NOT FOUND! Cannot delete.\n";
    }

    // Display Hash Table
    void display() {
        cout << "\n--- STUDENT HASH TABLE ---\n";
        cout << "Index\tRollNo\tName\tDepartment\n";
        for (int i = 0; i < SIZE; i++) {
            if (table[i].occupied)
                cout << i << "\t" << table[i].rollNo << "\t" << table[i].name << "\t" << table[i].dept << endl;
            else
                cout << i << "\t----\t----\t----\n";
        }
    }
};

int main() {
    HashTable ht;
    int choice, rollNo;
    string name, dept;

    while (true) {
        cout << "\n--- STUDENT DATABASE MENU ---\n";
        cout << "1. Insert Student\n2. Search Student\n3. Delete Student\n4. Display All\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 5) break;

        switch (choice) {
            case 1:
                cout << "Enter Roll No: ";
                cin >> rollNo;
                cout << "Enter Name: ";
                cin >> ws;
                getline(cin, name);
                cout << "Enter Department: ";
                getline(cin, dept);
                ht.insertRecord(rollNo, name, dept);
                break;

            case 2:
                cout << "Enter Roll No to search: ";
                cin >> rollNo;
                ht.searchRecord(rollNo);
                break;

            case 3:
                cout << "Enter Roll No to delete: ";
                cin >> rollNo;
                ht.deleteRecord(rollNo);
                break;

            case 4:
                ht.display();
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    }
    return 0;
}