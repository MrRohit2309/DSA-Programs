#include <iostream>
using namespace std;

// Node structure for doubly linked list
struct Node {
    int bit;
    Node* prev;
    Node* next;
};

// Function to insert a bit at the end of the list
Node* insertEnd(Node* head, int bit) {
    Node* newNode = new Node{bit, nullptr, nullptr};
    if (!head)
        return newNode;
    Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
    return head;
}

// Display the binary number
void display(Node* head) {
    Node* temp = head;
    while (temp) {
        cout << temp->bit;
        temp = temp->next;
    }
    cout << endl;
}

// Compute 1's complement
Node* onesComplement(Node* head) {
    Node* temp = head;
    Node* result = nullptr;
    while (temp) {
        result = insertEnd(result, 1 - temp->bit);
        temp = temp->next;
    }
    return result;
}

// Compute 2's complement
Node* twosComplement(Node* head) {
    Node* result = onesComplement(head);

    Node* temp = result;
    while (temp->next) temp = temp->next; // go to last

    int carry = 1;
    while (temp && carry) {
        int sum = temp->bit + carry;
        temp->bit = sum % 2;
        carry = sum / 2;
        temp = temp->prev;
    }

    if (carry) {
        Node* newNode = new Node{1, nullptr, result};
        result->prev = newNode;
        result = newNode;
    }

    return result;
}

// Add two binary numbers
Node* addBinary(Node* head1, Node* head2) {
    Node* temp1 = head1;
    Node* temp2 = head2;

    while (temp1 && temp1->next) temp1 = temp1->next;
    while (temp2 && temp2->next) temp2 = temp2->next;

    Node* result = nullptr;
    int carry = 0;

    while (temp1 || temp2 || carry) {
        int b1 = temp1 ? temp1->bit : 0;
        int b2 = temp2 ? temp2->bit : 0;
        int sum = b1 + b2 + carry;

        result = insertEnd(result, sum % 2);
        carry = sum / 2;

        if (temp1) temp1 = temp1->prev;
        if (temp2) temp2 = temp2->prev;
    }

    // Reverse result
    Node* prev = nullptr;
    Node* curr = result;
    Node* next = nullptr;

    while (curr) {
        next = curr->next;
        curr->next = prev;
        curr->prev = next;
        prev = curr;
        curr = next;
    }

    result = prev;
    return result;
}

int main() {
    Node* binary1 = nullptr;
    Node* binary2 = nullptr;
    int n, bit;

    cout << "Enter number of bits for first binary number: ";
    cin >> n;
    cout << "Enter bits (MSB to LSB) separated by space: ";
    for (int i = 0; i < n; i++) {
        cin >> bit;
        binary1 = insertEnd(binary1, bit);
    }

    cout << "\nFirst binary number: ";
    display(binary1);

    Node* ones1 = onesComplement(binary1);
    Node* twos1 = twosComplement(binary1);

    cout << "1's Complement: ";
    display(ones1);
    cout << "2's Complement: ";
    display(twos1);

    // Second binary input
    cout << "\nEnter number of bits for second binary number: ";
    cin >> n;
    cout << "Enter bits (MSB to LSB) separated by space: ";
    for (int i = 0; i < n; i++) {
        cin >> bit;
        binary2 = insertEnd(binary2, bit);
    }

    cout << "\nSecond binary number: ";
    display(binary2);

    Node* ones2 = onesComplement(binary2);
    Node* twos2 = twosComplement(binary2);

    cout << "1's Complement: ";
    display(ones2);
    cout << "2's Complement: ";
    display(twos2);

    Node* sum = addBinary(binary1, binary2);
    cout << "\nSum of two binary numbers: ";
    display(sum);

    return 0;
}
