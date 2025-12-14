#include <iostream>
#include <string>
using namespace std;

struct Node {
    string productCode;
    string productName;
    float price;
    int quantity;
    string dateReceived;
    string expiryDate;
    Node* left;
    Node* right;

    Node(string code, string name, float p, int qty, string recv, string exp) {
        productCode = code;
        productName = name;
        price = p;
        quantity = qty;
        dateReceived = recv;
        expiryDate = exp;
        left = right = nullptr;
    }
};

// Insert node (organized by productCode)
Node* insert(Node* root, string code, string name, float price,
             int qty, string recv, string exp) {

    if (!root)
        return new Node(code, name, price, qty, recv, exp);

    if (code < root->productCode)
        root->left = insert(root->left, code, name, price, qty, recv, exp);
    else if (code > root->productCode)
        root->right = insert(root->right, code, name, price, qty, recv, exp);

    return root;
}

// Helper function to find minimum node
Node* findMin(Node* root) {
    while (root && root->left)
        root = root->left;
    return root;
}

// Delete product by code
Node* deleteByCode(Node* root, string code) {
    if (!root) return nullptr;

    if (code < root->productCode)
        root->left = deleteByCode(root->left, code);
    else if (code > root->productCode)
        root->right = deleteByCode(root->right, code);
    else {
        // Node found
        if (!root->left && !root->right) { // leaf node
            delete root;
            return nullptr;
        }
        else if (!root->left) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (!root->right) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        else { // two children
            Node* temp = findMin(root->right);
            root->productCode = temp->productCode;
            root->productName = temp->productName;
            root->price = temp->price;
            root->quantity = temp->quantity;
            root->dateReceived = temp->dateReceived;
            root->expiryDate = temp->expiryDate;

            root->right = deleteByCode(root->right, temp->productCode);
        }
    }
    return root;
}

// Delete all expired items
Node* deleteExpired(Node* root, string today) {
    if (!root) return nullptr;

    root->left = deleteExpired(root->left, today);
    root->right = deleteExpired(root->right, today);

    if (root->expiryDate < today) {
        cout << "Deleting Expired Product: " << root->productName << endl;
        root = deleteByCode(root, root->productCode);
    }

    return root;
}

// Display inorder
void inorder(Node* root) {
    if (!root) return;

    inorder(root->left);
    cout << "\nCode: " << root->productCode
         << ", Name: " << root->productName
         << ", Price: " << root->price
         << ", Qty: " << root->quantity
         << ", Received: " << root->dateReceived
         << ", Expiry: " << root->expiryDate << endl;
    inorder(root->right);
}

int main() {
    Node* root = nullptr;
    int choice, qty;
    float price;
    string code, name, recv, exp, today;

    cout << "Enter Today's Date (YYYY-MM-DD): ";
    cin >> today;

    while (true) {
        cout << "\n--- PRODUCT INVENTORY MENU ---\n";
        cout << "1. Insert Product\n";
        cout << "2. Delete Product by Code\n";
        cout << "3. Delete All Expired Products\n";
        cout << "4. Display Inventory (Inorder)\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Product Code: ";
            cin >> code;
            cout << "Enter Product Name: ";
            cin >> name;
            cout << "Enter Price: ";
            cin >> price;
            cout << "Enter Quantity: ";
            cin >> qty;
            cout << "Enter Date Received (YYYY-MM-DD): ";
            cin >> recv;
            cout << "Enter Expiry Date (YYYY-MM-DD): ";
            cin >> exp;

            root = insert(root, code, name, price, qty, recv, exp);
            cout << "Product Added Successfully!\n";
            break;

        case 2:
            cout << "Enter Product Code to Delete: ";
            cin >> code;
            root = deleteByCode(root, code);
            cout << "Product Deleted (if existed).\n";
            break;

        case 3:
            root = deleteExpired(root, today);
            cout << "Expired products removed.\n";
            break;

        case 4:
            cout << "\n--- INVENTORY LIST ---\n";
            inorder(root);
            break;

        case 5:
            cout << "Exiting Program...\n";
            return 0;

        default:
            cout << "Invalid choice, try again.\n";
        }
    }
}