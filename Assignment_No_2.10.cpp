/* Aim: - Given a list, split it into two sublists — one for the front half, and one for the back half.
   If the number of elements is odd, the extra element should go in the front list.
   Example: list {2, 3, 5, 7, 11} → front {2,3,5}, back {7,11}
*/

#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

// Insert element at end
Node* insertEnd(Node* head, int val) {
    Node* newNode = new Node{val, nullptr};
    if (!head) return newNode;

    Node* temp = head;
    while (temp->next)
        temp = temp->next;
    temp->next = newNode;
    return head;
}

// Split function
void frontBackSplit(Node* source, Node*& front, Node*& back) {
    if (!source || !source->next) {
        front = source;
        back = nullptr;
        return;
    }

    Node* slow = source;
    Node* fast = source->next;

    while (fast) {
        fast = fast->next;
        if (fast) {
            slow = slow->next;
            fast = fast->next;
        }
    }

    front = source;
    back = slow->next;
    slow->next = nullptr;
}

// Display list
void display(Node* head) {
    if (!head) {
        cout << "(empty)";
        return;
    }
    while (head) {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}

int main() {
    Node* head = nullptr;
    Node* front = nullptr;
    Node* back = nullptr;

    int n, val;

    cout << "Enter number of elements: ";
    cin >> n;

    if (n <= 0) {
        cout << "List is empty. Nothing to split.\n";
        return 0;
    }

    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) {
        cin >> val;
        head = insertEnd(head, val);
    }

    cout << "\nOriginal List: ";
    display(head);

    // Split list
    frontBackSplit(head, front, back);

    cout << "Front List: ";
    display(front);

    cout << "Back List: ";
    display(back);

    return 0;
}
