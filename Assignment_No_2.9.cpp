/* Aim : - WAP to create a doubly linked list and perform following operations on it.
   A) Insert (all cases)   B) Delete (all cases)
*/

#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;
};

// Insert at beginning
Node* insertAtBeginning(Node* head, int val) {
    Node* newNode = new Node{val, head, nullptr};
    if (head) head->prev = newNode;
    return newNode;
}

// Insert at end
Node* insertAtEnd(Node* head, int val) {
    Node* newNode = new Node{val, nullptr, nullptr};
    if (!head) return newNode;

    Node* temp = head;
    while (temp->next) temp = temp->next;

    temp->next = newNode;
    newNode->prev = temp;
    return head;
}

// Insert after a given value
Node* insertAfter(Node* head, int key, int val) {
    Node* temp = head;
    while (temp && temp->data != key) temp = temp->next;

    if (!temp) {
        cout << "Value " << key << " not found!\n";
        return head;
    }

    Node* newNode = new Node{val, temp->next, temp};
    if (temp->next) temp->next->prev = newNode;
    temp->next = newNode;
    return head;
}

// Delete from beginning
Node* deleteBeginning(Node* head) {
    if (!head) {
        cout << "List is empty!\n";
        return head;
    }

    Node* temp = head;
    head = head->next;
    if (head) head->prev = nullptr;
    delete temp;
    return head;
}

// Delete from end
Node* deleteEnd(Node* head) {
    if (!head) {
        cout << "List is empty!\n";
        return head;
    }

    Node* temp = head;
    if (!temp->next) {  // only one node
        delete temp;
        return nullptr;
    }

    while (temp->next) temp = temp->next;
    temp->prev->next = nullptr;
    delete temp;
    return head;
}

// Delete specific value
Node* deleteValue(Node* head, int val) {
    Node* temp = head;
    while (temp && temp->data != val) temp = temp->next;

    if (!temp) {
        cout << "Value not found!\n";
        return head;
    }

    if (temp->prev) temp->prev->next = temp->next;
    else head = temp->next;

    if (temp->next) temp->next->prev = temp->prev;

    delete temp;
    return head;
}

// Display list
void display(Node* head) {
    cout << "List: ";
    while (head) {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}

int main() {
    Node* head = nullptr;
    int choice, val, key;

    do {
        cout << "\n--- DOUBLY LINKED LIST MENU ---\n";
        cout << "1. Insert at Beginning\n";
        cout << "2. Insert at End\n";
        cout << "3. Insert After a Value\n";
        cout << "4. Delete from Beginning\n";
        cout << "5. Delete from End\n";
        cout << "6. Delete a Specific Value\n";
        cout << "7. Display List\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value: ";
            cin >> val;
            head = insertAtBeginning(head, val);
            break;

        case 2:
            cout << "Enter value: ";
            cin >> val;
            head = insertAtEnd(head, val);
            break;

        case 3:
            cout << "Enter value after which to insert: ";
            cin >> key;
            cout << "Enter new value: ";
            cin >> val;
            head = insertAfter(head, key, val);
            break;

        case 4:
            head = deleteBeginning(head);
            break;

        case 5:
            head = deleteEnd(head);
            break;

        case 6:
            cout << "Enter value to delete: ";
            cin >> val;
            head = deleteValue(head, val);
            break;

        case 7:
            display(head);
            break;

        case 0:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
