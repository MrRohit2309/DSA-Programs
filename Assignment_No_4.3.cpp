#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};

// Insert into BST
Node* insert(Node* root, int val) {
    if (!root) return new Node(val);

    if (val < root->data)
        root->left = insert(root->left, val);
    else if (val > root->data)
        root->right = insert(root->right, val);

    return root;
}

// Find Minimum in BST
int findMin(Node* root) {
    if (!root) {
        cout << "Tree is empty.\n";
        return -1;
    }
    while (root->left != nullptr)
        root = root->left;
    return root->data;
}

// Find Maximum in BST
int findMax(Node* root) {
    if (!root) {
        cout << "Tree is empty.\n";
        return -1;
    }
    while (root->right != nullptr)
        root = root->right;
    return root->data;
}

// Level Order Traversal (Breadth-First)
void levelOrder(Node* root) {
    if (!root) {
        cout << "Tree is empty.\n";
        return;
    }

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* temp = q.front();
        q.pop();
        cout << temp->data << " ";

        if (temp->left)  q.push(temp->left);
        if (temp->right) q.push(temp->right);
    }
}

int main() {
    Node* root = nullptr;
    int choice, value;

    while (true) {
        cout << "\n--- BINARY SEARCH TREE MENU ---\n";
        cout << "1. Insert Node\n";
        cout << "2. Level Order Display\n";
        cout << "3. Find Minimum\n";
        cout << "4. Find Maximum\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value;
                root = insert(root, value);
                break;

            case 2:
                cout << "Level Order Traversal: ";
                levelOrder(root);
                cout << endl;
                break;

            case 3:
                cout << "Minimum value in BST: " << findMin(root) << endl;
                break;

            case 4:
                cout << "Maximum value in BST: " << findMax(root) << endl;
                break;

            case 5:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice. Try again!\n";
        }
    }
}