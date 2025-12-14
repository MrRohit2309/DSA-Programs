#include <iostream>
#include <string>
using namespace std;

struct Node {
    string productName;
    string productCode;
    float price;
    int quantity;
    string dateReceived;
    string expiryDate;
    Node* left;
    Node* right;

    Node(string code, string name, float p, int qty, string received, string expiry) {
        productCode = code;
        productName = name;
        price = p;
        quantity = qty;
        dateReceived = received;
        expiryDate = expiry;
        left = right = nullptr;
    }
};

// Insert product (organized by product name)
Node* insert(Node* root, string code, string name, float price, int qty,
             string received, string expiry) {
    if (!root)
        return new Node(code, name, price, qty, received, expiry);

    if (name < root->productName)
        root->left = insert(root->left, code, name, price, qty, received, expiry);
    else if (name > root->productName)
        root->right = insert(root->right, code, name, price, qty, received, expiry);

    return root;
}

// Display full inventory in inorder (alphabetical order)
void inorder(Node* root) {
    if (!root) return;

    inorder(root->left);
    cout << "\nProduct Name: " << root->productName
         << "\nCode: " << root->productCode
         << "\nPrice: " << root->price
         << "\nQuantity: " << root->quantity
         << "\nDate Received: " << root->dateReceived
         << "\nExpiry Date: " << root->expiryDate << endl;
    inorder(root->right);
}

// Preorder traversal for expired items
void listExpired(Node* root, string today) {
    if (!root) return;

    if (root->expiryDate < today) {
        cout << "Expired Product -> " << root->productName 
             << " | Code: " << root->productCode 
             << " | Expired On: " << root->expiryDate << endl;
    }
    listExpired(root->left, today);
    listExpired(root->right, today);
}

int main() {
    Node* root = nullptr;
    int choice, qty;
    float price;
    string code, name, received, expiry, today;

    cout << "Enter today's date (YYYY-MM-DD): ";
    cin >> today;

    while (true) {
        cout << "\n--- PRODUCT INVENTORY MENU ---\n";
        cout << "1. Insert Product\n";
        cout << "2. Display Inventory (Inorder)\n";
        cout << "3. List Expired Products (Preorder)\n";
        cout << "4. Exit\n";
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
            cin >> received;
            cout << "Enter Expiry Date (YYYY-MM-DD): ";
            cin >> expiry;

            root = insert(root, code, name, price, qty, received, expiry);
            cout << "Product Inserted Successfully!\n";
            break;

        case 2:
            cout << "\n--- INVENTORY IN SORTED ORDER ---\n";
            inorder(root);
            break;

        case 3:
            cout << "\n--- EXPIRED PRODUCTS LIST ---\n";
            listExpired(root, today);
            break;

        case 4:
            cout << "Exiting Program...\n";
            return 0;

        default:
            cout << "Invalid choice! Try again.\n";
        }
    }
}