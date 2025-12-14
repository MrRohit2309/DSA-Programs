#include <iostream>
#include <list>
using namespace std;

#define SIZE 10   // Size of hash table

class HashTable {
    list<int> table[SIZE];   // Array of linked lists

public:
    // Hash function
    int hashFunction(int key) {
        return key % SIZE;
    }

    // Insert key
    void insert(int key) {
        int index = hashFunction(key);
        table[index].push_back(key);
        cout << "Inserted " << key << " at index " << index << endl;
    }

    // Search key
    void search(int key) {
        int index = hashFunction(key);
        for (int value : table[index]) {
            if (value == key) {
                cout << "Key " << key << " found at index " << index << endl;
                return;
            }
        }
        cout << "Key " << key << " not found!" << endl;
    }

    // Delete key
    void remove(int key) {
        int index = hashFunction(key);
        for (auto it = table[index].begin(); it != table[index].end(); it++) {
            if (*it == key) {
                table[index].erase(it);
                cout << "Key " << key << " deleted from index " << index << endl;
                return;
            }
        }
        cout << "Key " << key << " not found. Cannot delete.\n";
    }

    // Display hash table
    void display() {
        cout << "\nHash Table:\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << " -> ";
            for (int val : table[i]) {
                cout << val << " -> ";
            }
            cout << "NULL" << endl;
        }
    }
};

int main() {
    HashTable ht;
    int choice, key;

    while (true) {
        cout << "\n--- HASH TABLE USING LINKED LISTS ---\n";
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
                ht.remove(key);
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