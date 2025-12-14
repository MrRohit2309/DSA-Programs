#include <iostream>
#include <string>
using namespace std;

#define SIZE 10   // size of hash table

struct Faculty {
    int id;
    string name;
    string dept;
    bool occupied;
};

class HashTable {
    Faculty table[SIZE];

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) {
            table[i].occupied = false;
        }
    }

    int hashFunction(int key) {
        return key % SIZE;
    }

    // Insert faculty record
    void insertRecord(int id, string name, string dept) {
        int index = hashFunction(id);
        int start_index = index;

        while (table[index].occupied) {
            index = (index + 1) % SIZE;
            if (index == start_index) {
                cout << "Hash Table Full! Cannot insert.\n";
                return;
            }
        }

        table[index].id = id;
        table[index].name = name;
        table[index].dept = dept;
        table[index].occupied = true;

        cout << "Record inserted at index " << index << endl;
    }

    // Search faculty record
    void searchRecord(int id) {
        int index = hashFunction(id);
        int start_index = index;

        while (table[index].occupied) {
            if (table[index].id == id) {
                cout << "\nRecord Found:\n";
                cout << "Faculty ID: " << table[index].id << "\nName: " << table[index].name
                     << "\nDepartment: " << table[index].dept << endl;
                return;
            }
            index = (index + 1) % SIZE;
            if (index == start_index) break;
        }
        cout << "Record not found!\n";
    }

    // Delete faculty record
    void deleteRecord(int id) {
        int index = hashFunction(id);
        int start_index = index;

        while (table[index].occupied) {
            if (table[index].id == id) {
                table[index].occupied = false;
                cout << "Record deleted successfully.\n";
                return;
            }
            index = (index + 1) % SIZE;
            if (index == start_index) break;
        }
        cout << "Record not found. Cannot delete.\n";
    }

    // Display hash table
    void display() {
        cout << "\n--- Faculty Hash Table ---\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << ": ";
            if (table[i].occupied) {
                cout << "[" << table[i].id << ", " << table[i].name << ", " << table[i].dept << "]";
            } else {
                cout << "----";
            }
            cout << endl;
        }
    }
};

int main() {
    HashTable ht;
    int choice, id;
    string name, dept;

    while (true) {
        cout << "\n--- FACULTY DATABASE SYSTEM ---\n";
        cout << "1. Insert Record\n2. Search Record\n3. Delete Record\n4. Display\n5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 5) break;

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
                cout << "Enter ID to delete: ";
                cin >> id;
                ht.deleteRecord(id);
                break;

            case 4:
                ht.display();
                break;

            default:
                cout << "Invalid choice!\n";
        }
    }
    return 0;
}