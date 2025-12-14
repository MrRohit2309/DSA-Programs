#include <iostream>
#include <string>
using namespace std;

struct Node {
    int empid;
    string name;
    double salary;
    Node* left;
    Node* right;

    Node(int id, string n, double sal) {
        empid = id;
        name = n;
        salary = sal;
        left = right = nullptr;
    }
};

// Insert employee in BST
Node* insertRecord(Node* root, int id, string name, double salary) {
    if (!root) return new Node(id, name, salary);

    if (id < root->empid)
        root->left = insertRecord(root->left, id, name, salary);
    else if (id > root->empid)
        root->right = insertRecord(root->right, id, name, salary);

    return root;
}

// Search employee by empid
Node* searchRecord(Node* root, int id) {
    if (!root || root->empid == id)
        return root;
    if (id < root->empid)
        return searchRecord(root->left, id);
    return searchRecord(root->right, id);
}

// Display employees sorted by empid (Ascending)
void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << "EMPID: " << root->empid
         << ", Name: " << root->name
         << ", Salary: " << root->salary << endl;
    inorder(root->right);
}

int main() {
    Node* root = nullptr;
    int choice, id;
    string name;
    double salary;

    while (true) {
        cout << "\n--- EMPLOYEE BST SYSTEM ---\n";
        cout << "1. Insert Employee Record\n";
        cout << "2. Search Employee Record\n";
        cout << "3. Display Sorted Records\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                cout << "Enter Employee ID: ";
                cin >> id;
                cout << "Enter Name: ";
                cin >> name;
                cout << "Enter Salary: ";
                cin >> salary;

                root = insertRecord(root, id, name, salary);
                cout << "Record Inserted.\n";
                break;

            case 2:
                cout << "Enter Employee ID to search: ";
                cin >> id;
                {
                    Node* result = searchRecord(root, id);
                    if (result)
                        cout << "Record Found -> " << result->empid
                             << ", " << result->name
                             << ", " << result->salary << endl;
                    else
                        cout << "Employee not found.\n";
                }
                break;

            case 3:
                cout << "\n--- Sorted Employee Records (Ascending by EMPID) ---\n";
                inorder(root);
                break;

            case 4:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    }
}