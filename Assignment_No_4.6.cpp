#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    int marks;
    int rollNo;   // will be assigned later
    Node* left;
    Node* right;

    Node(string n, int m) {
        name = n;
        marks = m;
        rollNo = 0;
        left = right = nullptr;
    }
};

// Insert student according to marks
Node* insert(Node* root, string name, int marks) {
    if (!root)
        return new Node(name, marks);

    if (marks < root->marks)
        root->left = insert(root->left, name, marks);
    else
        root->right = insert(root->right, name, marks);

    return root;
}

// Assign roll numbers (reverse inorder → highest marks first)
void assignRollNumbers(Node* root, int &roll) {
    if (!root) return;
    assignRollNumbers(root->right, roll);
    root->rollNo = roll++;
    assignRollNumbers(root->left, roll);
}

// Display student details (inorder)
void display(Node* root) {
    if (!root) return;
    display(root->left);
    cout << "Name: " << root->name << ", Marks: " << root->marks
         << ", Roll No: " << root->rollNo << endl;
    display(root->right);
}

int main() {
    Node* root = nullptr;
    int n;
    string name;
    int marks;

    cout << "Enter number of students: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter name of student " << i+1 << ": ";
        cin >> name;
        cout << "Enter marks: ";
        cin >> marks;
        root = insert(root, name, marks);
    }

    int roll = 1;
    assignRollNumbers(root, roll);

    cout << "\n--- Final Student List with Roll Numbers ---\n";
    display(root);

    return 0;
}