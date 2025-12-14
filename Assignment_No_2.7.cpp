#include <iostream>
using namespace std;

struct Node {
    int coef, exp;
    Node* next;
};

// Insert term in descending exponent order
Node* insert(Node* head, int c, int e) {
    Node* newNode = new Node{c, e, nullptr};

    if (!head || e > head->exp) { // Insert at beginning
        newNode->next = head;
        return newNode;
    }

    Node* temp = head;
    while (temp->next && temp->next->exp >= e)
        temp = temp->next;

    newNode->next = temp->next;
    temp->next = newNode;
    return head;
}

// Polynomial addition
Node* addPolynomials(Node* p1, Node* p2) {
    Node* result = nullptr;

    while (p1 && p2) {
        if (p1->exp > p2->exp) {
            result = insert(result, p1->coef, p1->exp);
            p1 = p1->next;
        } else if (p1->exp < p2->exp) {
            result = insert(result, p2->coef, p2->exp);
            p2 = p2->next;
        } else {
            result = insert(result, p1->coef + p2->coef, p1->exp);
            p1 = p1->next;
            p2 = p2->next;
        }
    }

    while (p1) {
        result = insert(result, p1->coef, p1->exp);
        p1 = p1->next;
    }

    while (p2) {
        result = insert(result, p2->coef, p2->exp);
        p2 = p2->next;
    }

    return result;
}

// Display polynomial
void display(Node* head) {
    while (head) {
        cout << head->coef << "x^" << head->exp;
        if (head->next) cout << " + ";
        head = head->next;
    }
    cout << endl;
}

int main() {
    Node* p1 = nullptr;
    Node* p2 = nullptr;
    int n, coef, exp;

    cout << "Enter number of terms for Polynomial 1: ";
    cin >> n;
    cout << "Enter coefficient and exponent (e.g., 5 3 for 5x^3):" << endl;
    for (int i = 0; i < n; i++) {
        cout << "Term " << i + 1 << ": ";
        cin >> coef >> exp;
        p1 = insert(p1, coef, exp);
    }

    cout << "\nEnter number of terms for Polynomial 2: ";
    cin >> n;
    cout << "Enter coefficient and exponent:" << endl;
    for (int i = 0; i < n; i++) {
        cout << "Term " << i + 1 << ": ";
        cin >> coef >> exp;
        p2 = insert(p2, coef, exp);
    }

    cout << "\nPolynomial 1: ";
    display(p1);
    cout << "Polynomial 2: ";
    display(p2);

    Node* sum = addPolynomials(p1, p2);
    cout << "\nSum: ";
    display(sum);

    return 0;
}