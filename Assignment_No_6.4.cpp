#include <iostream>
#include <list>
#include <string>
using namespace std;

#define SIZE 10   // Size of hash table

// Structure to store student data
struct Student {
    int rollNo;
    string name;
    double marks;
};

class HashTable {
    list<Student> table[SIZE];   // Array of linked lists

public:
    int hashFunction(int rollNo) {
        return rollNo % SIZE;
    }

    // Insert student record
    void insertRecord(int rollNo, string name, double marks) {
        Student s{rollNo, name, marks};
        int index = hashFunction(rollNo);
        table[index].push_back(s);
        cout << "Record inserted at index " << index << endl;
    }

    // Search student
    void searchRecord(int rollNo) {
        int index = hashFunction(rollNo);
        for (auto &s : table[index]) {
            if (s.rollNo == rollNo) {
                cout << "\nRecord Found:\n";
                cout << "Roll No: " << s.rollNo << "\nName: " << s.name 
                     << "\nMarks: " << s.marks << endl;
                return;
            }
        }
        cout << "Record not found!\n";
    }

    // Delete student
    void deleteRecord(int rollNo) {
        int index = hashFunction(rollNo);
        for (auto it = table[index].begin(); it != table[index].end(); it++) {
            if (it->rollNo == rollNo) {
                table[index].erase(it);
                cout << "Record deleted successfully\n";
                return;
            }
        }
        cout << "Record not found. Cannot delete.\n";
    }

    // Display all records
    void display() {
        cout << "\n--- Hash Table Records ---\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << " -> ";
            for (auto &s : table[i]) {
                cout << "[" << s.rollNo << ", " << s.name << ", " << s.marks << "] -> ";
            }
            cout << "NULL\n";
        }
    }
};

int main() {
    HashTable ht;
    int choice, rollNo;
    string name;
    double marks;

    while (true) {
        cout << "\n--- STUDENT HASH TABLE ---\n";
        cout << "1. Insert Record\n2. Search Record\n3. Delete Record\n4. Display All\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 5) break;

        switch (choice) {
        case 1:
            cout << "Enter Roll No: ";
            cin >> rollNo;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Marks: ";
            cin >> marks;
            ht.insertRecord(rollNo, name, marks);
            break;

        case 2:
            cout << "Enter Roll No to Search: ";
            cin >> rollNo;
            ht.searchRecord(rollNo);
            break;

        case 3:
            cout << "Enter Roll No to Delete: ";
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