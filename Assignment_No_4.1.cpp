#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

class BST {
public:
    Node* root;

    BST() {
        root = nullptr;
    }

    Node* createNode(int value) {
        Node* newNode = new Node();
        newNode->data = value;
        newNode->left = newNode->right = nullptr;
        return newNode;
    }

    // Insert into BST
    Node* insert(Node* root, int value) {
        if (root == nullptr) {
            return createNode(value);
        }
        if (value < root->data)
            root->left = insert(root->left, value);
        else if (value > root->data)
            root->right = insert(root->right, value);
        return root;
    }

    // Find minimum for delete operation
    Node* findMin(Node* root) {
        while (root->left != nullptr)
            root = root->left;
        return root;
    }

    // Delete from BST
    Node* deleteNode(Node* root, int value) {
        if (root == nullptr)
            return root;

        if (value < root->data)
            root->left = deleteNode(root->left, value);
        else if (value > root->data)
            root->right = deleteNode(root->right, value);
        else {
            if (root->left == nullptr && root->right == nullptr) {
                delete root;
                return nullptr;
            }
            else if (root->left == nullptr) {
                Node* temp = root->right;
                delete root;
                return temp;
            }
            else if (root->right == nullptr) {
                Node* temp = root->left;
                delete root;
                return temp;
            }
            Node* temp = findMin(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data);
        }
        return root;
    }

    // Level order traversal
    void levelOrder(Node* root) {
        if (root == nullptr) {
            cout << "Tree is empty.\n";
            return;
        }

        queue<Node*> q;
        q.push(root);

        cout << "Level Order Traversal: ";

        while (!q.empty()) {
            Node* temp = q.front();
            q.pop();
            cout << temp->data << " ";

            if (temp->left != nullptr) q.push(temp->left);
            if (temp->right != nullptr) q.push(temp->right);
        }
        cout << endl;
    }
};


int main() {
    BST tree;
    int choice, value;

    while (true) {
        cout << "\n--- BINARY SEARCH TREE MENU ---\n";
        cout << "1. Insert Node\n";
        cout << "2. Delete Node\n";
        cout << "3. Level Order Display\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value;
                tree.root = tree.insert(tree.root, value);
                break;

            case 2:
                cout << "Enter value to delete: ";
                cin >> value;
                tree.root = tree.deleteNode(tree.root, value);
                break;

            case 3:
                tree.levelOrder(tree.root);
                break;

            case 4:
                cout << "Program terminated.\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}