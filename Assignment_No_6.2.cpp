#include <iostream>
#include <list>
using namespace std;

#define SIZE 10   // Hash table size

class HashTable {
    list<int> table[SIZE];   // Array of linked lists

public:
    // Hash Function
    int hashFunction(int key) {
        return key % SIZE;
    }

    // Insert a key
    void insert(int key) {
        int index = hashFunction(key);
        table[index].push_back(key);
        cout << "Inserted " << key << " at index " << index << endl;
    }

    // Search a key
    bool search(int key) {
        int index = hashFunction(key);
        for (int val : table[index]) {
            if (val == key) {
                cout << key << " found at index " << index << endl;
                return true;
            }
        }
        cout << key << " not found in table.\n";
        return false;
    }

    // Delete a key
    void removeKey(int key) {
        int index = hashFunction(key);
        for (auto it = table[index].begin(); it != table[index].end(); it++) {
            if (*it == key) {
                table[index].erase(it);
                cout << key << " deleted from index " << index << endl;
                return;
            }
        }
        cout << key << " not found, cannot delete.\n";
    }

    // Display hash table
    void display() {
        cout << "\nHash Table:\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << " --> ";
            for (int x : table[i]) {
                cout << x << " -> ";
            }
            cout << "NULL" << endl;
        }
    }
};

int main() {
    HashTable ht;
    int choice, key;

    while (true) {
        cout << "\n--- HASH TABLE (Separate Chaining) ---\n";
        cout << "1. Insert\n2. Search\n3. Delete\n4. Display\n5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 5) break;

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
                ht.removeKey(key);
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