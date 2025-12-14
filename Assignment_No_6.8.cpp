#include <iostream>
#include <string>
using namespace std;

#define SIZE 10   // Hash Table size

struct Employee {
    int id;
    string name;
    string dept;
    bool occupied;
};

class HashTable {
    Employee table[SIZE];

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) {
            table[i].occupied = false;
        }
    }

    // Mid-Square Hash Function
    int midSquareHash(int key) {
        long long square = (long long) key * key;
        string s = to_string(square);

        // Extract middle digit(s)
        int len = s.length();
        int midIndex = len / 2;

        int midVal;
        if (len % 2 == 0)
            midVal = (s[midIndex - 1] - '0') * 10 + (s[midIndex] - '0'); // two middle digits
        else
            midVal = s[midIndex] - '0'; // single digit

        return midVal % SIZE;
    }

    // Insert Employee Record
    void insertRecord(int id, string name, string dept) {
        int index = midSquareHash(id);

        if (!table[index].occupied) {
            table[index] = {id, name, dept, true};
            cout << "Inserted at index: " << index << endl;
            return;
        }

        // Collision Handling using Linear Probing
        cout << "Collision occurred at index " << index << ". Using Linear Probing...\n";
        int start = index;
        do {
            index = (index + 1) % SIZE;
            if (!table[index].occupied) {
                table[index] = {id, name, dept, true};
                cout << "Inserted at index: " << index << endl;
                return;
            }
        } while (index != start);

        cout << "Hash Table Full! Cannot insert.\n";
    }

    // Search Employee
    void searchRecord(int id) {
        int index = midSquareHash(id);
        int start = index;

        while (table[index].occupied) {
            if (table[index].id == id) {
                cout << "\nRecord Found:\n";
                cout << "ID: " << table[index].id << "\nName: " << table[index].name
                     << "\nDepartment: " << table[index].dept << endl;
                return;
            }
            index = (index + 1) % SIZE;
            if (index == start) break;
        }

        cout << "Record Not Found!\n";
    }

    // Display Table
    void display() {
        cout << "\n--- EMPLOYEE HASH TABLE ---\n";
        cout << "Index\tID\tName\tDepartment\n";
        for (int i = 0; i < SIZE; i++) {
            if (table[i].occupied)
                cout << i << "\t" << table[i].id << "\t" << table[i].name << "\t" << table[i].dept << endl;
            else
                cout << i << "\t----\t----\t----\n";
        }
    }
};

int main() {
    HashTable ht;
    int choice, id;
    string name, dept;

    while (true) {
        cout << "\n--- EMPLOYEE DATABASE MENU ---\n";
        cout << "1. Insert Employee\n2. Search Employee\n3. Display Table\n4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 4) break;

        switch (choice) {
            case 1:
                cout << "Enter Employee ID: ";
                cin >> id;
                cout << "Enter Name: ";
                cin >> ws;
                getline(cin, name);
                cout << "Enter Department: ";
                getline(cin, dept);
                ht.insertRecord(id, name, dept);
                break;

            case 2:
                cout << "Enter Employee ID to search: ";
                cin >> id;
                ht.searchRecord(id);
                break;

            case 3:
                ht.display();
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    }
    return 0;
}