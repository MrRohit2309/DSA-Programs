#include <iostream>
using namespace std;

#define SIZE 10   // Hash table size

class HashTable {
    int table[SIZE];

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = -1;  // -1 means empty slot
    }

    // Hash Function
    int hashFunction(int key) {
        return key % SIZE;
    }

    // Insert using Linear Probing
    void insert(int key) {
        int index = hashFunction(key);

        if (table[index] == -1) {
            table[index] = key;
            cout << "Inserted at index " << index << endl;
        } else {
            cout << "Collision occurred at index " << index << " -> Applying Linear Probing\n";
            int i = (index + 1) % SIZE;

            while (i != index && table[i] != -1)
                i = (i + 1) % SIZE;

            if (i == index)
                cout << "Hash Table is Full, Cannot Insert!\n";
            else {
                table[i] = key;
                cout << "Inserted at index " << i << endl;
            }
        }
    }

    // Search key
    void search(int key) {
        int index = hashFunction(key);
        int i = index;

        while (table[i] != -1) {
            if (table[i] == key) {
                cout << "Key found at index " << i << endl;
                return;
            }
            i = (i + 1) % SIZE;
            if (i == index) break;  // full loop
        }
        cout << "Key not found!\n";
    }

    // Delete key
    void remove(int key) {
        int index = hashFunction(key);
        int i = index;

        while (table[i] != -1) {
            if (table[i] == key) {
                table[i] = -1;
                cout << "Key " << key << " deleted.\n";
                return;
            }
            i = (i + 1) % SIZE;
            if (i == index) break;
        }
        cout << "Key not found! Cannot delete.\n";
    }

    // Display Hash Table
    void display() {
        cout << "\nHash Table:\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << " -> " << table[i] << endl;
        }
    }
};

int main() {
    HashTable ht;
    int choice, key;

    while (true) {
        cout << "\n--- HASH TABLE MENU (Linear Probing) ---\n";
        cout << "1. Insert\n2. Search\n3. Delete\n4. Display\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter key to insert: ";
                cin >> key;
                ht.insert(key);
                break;

            case 2:
                cout << "Enter key to search: ";
                cin >> key;
                ht.search(key);
                break;

            case 3:
                cout << "Enter key to delete: ";
                cin >> key;
                ht.remove(key);
                break;

            case 4:
                ht.display();
                break;

            case 5:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    }

    return 0;
}