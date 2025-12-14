#include <iostream>
#include <stack>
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

// Insert node in binary tree (level order insertion)
Node* insert(Node* root, int val) {
    if (!root)
        return new Node(val);

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* temp = q.front();
        q.pop();

        if (!temp->left) {
            temp->left = new Node(val);
            break;
        } else
            q.push(temp->left);

        if (!temp->right) {
            temp->right = new Node(val);
            break;
        } else
            q.push(temp->right);
    }
    return root;
}

// Non-recursive Inorder traversal
void inorderNonRec(Node* root) {
    stack<Node*> st;
    Node* curr = root;

    while (curr || !st.empty()) {
        while (curr) {
            st.push(curr);
            curr = curr->left;
        }
        curr = st.top();
        st.pop();
        cout << curr->data << " ";
        curr = curr->right;
    }
}

// Non-recursive Preorder traversal
void preorderNonRec(Node* root) {
    if (!root) return;

    stack<Node*> st;
    st.push(root);

    while (!st.empty()) {
        Node* temp = st.top();
        st.pop();
        cout << temp->data << " ";

        if (temp->right) st.push(temp->right);
        if (temp->left)  st.push(temp->left);
    }
}

// Count leaf nodes
int countLeaf(Node* root) {
    if (!root) return 0;

    queue<Node*> q;
    q.push(root);
    int count = 0;

    while (!q.empty()) {
        Node* temp = q.front();
        q.pop();

        if (!temp->left && !temp->right) count++;

        if (temp->left)  q.push(temp->left);
        if (temp->right) q.push(temp->right);
    }
    return count;
}

// Mirror Image of Tree
Node* mirrorTree(Node* root) {
    if (!root) return nullptr;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* temp = q.front();
        q.pop();

        swap(temp->left, temp->right);

        if (temp->left) q.push(temp->left);
        if (temp->right) q.push(temp->right);
    }
    return root;
}

// Level order display
void levelOrder(Node* root) {
    if (!root) return;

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
        cout << "\n--- BINARY TREE MENU ---\n";
        cout << "1. Insert Node\n";
        cout << "2. Inorder Traversal (Non-Recursive)\n";
        cout << "3. Preorder Traversal (Non-Recursive)\n";
        cout << "4. Count Leaf Nodes\n";
        cout << "5. Mirror Image of Tree\n";
        cout << "6. Level Order Display\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value;
                root = insert(root, value);
                break;

            case 2:
                cout << "Inorder Traversal: ";
                inorderNonRec(root);
                cout << endl;
                break;

            case 3:
                cout << "Preorder Traversal: ";
                preorderNonRec(root);
                cout << endl;
                break;

            case 4:
                cout << "Number of Leaf Nodes: " << countLeaf(root) << endl;
                break;

            case 5:
                root = mirrorTree(root);
                cout << "Mirror Image Created.\n";
                break;

            case 6:
                cout << "Level Order Traversal: ";
                levelOrder(root);
                cout << endl;
                break;

            case 7:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}