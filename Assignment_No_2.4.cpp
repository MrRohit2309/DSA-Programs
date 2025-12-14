#include <iostream>
using namespace std;

// Node structure for linked list
struct Node {
    int rollNo;
    Node* next;
};

// Insert a student at the END of the list
Node* insert(Node* head, int rollNo) {
    Node* newNode = new Node;
    newNode->rollNo = rollNo;
    newNode->next = nullptr;

    if (head == nullptr)
        return newNode;

    Node* temp = head;
    while (temp->next != nullptr)
        temp = temp->next;

    temp->next = newNode;
    return head;
}

// Check if roll number exists
bool exists(Node* head, int rollNo) {
    Node* temp = head;
    while (temp != nullptr) {
        if (temp->rollNo == rollNo)
            return true;
        temp = temp->next;
    }
    return false;
}

// Display list
void display(Node* head) {
    if (head == nullptr) {
        cout << "(none)";
        return;
    }
    Node* temp = head;
    while (temp != nullptr) {
        cout << temp->rollNo << " ";
        temp = temp->next;
    }
}

// Students who like both Cricket & Football
Node* intersection(Node* A, Node* B) {
    Node* result = nullptr;
    Node* temp = A;

    while (temp != nullptr) {
        if (exists(B, temp->rollNo)) {
            result = insert(result, temp->rollNo);
        }
        temp = temp->next;
    }
    return result;
}

// Students who like either but not both (symmetric difference)
Node* symmetricDifference(Node* A, Node* B) {
    Node* result = nullptr;
    Node* temp = A;

    while (temp != nullptr) {
        if (!exists(B, temp->rollNo)) {
            result = insert(result, temp->rollNo);
        }
        temp = temp->next;
    }

    temp = B;
    while (temp != nullptr) {
        if (!exists(A, temp->rollNo)) {
            result = insert(result, temp->rollNo);
        }
        temp = temp->next;
    }
    return result;
}

// Students who like neither
int countNeither(Node* A, Node* B, int totalStudents) {
    Node* unionAB = nullptr;
    Node* temp = A;

    while (temp != nullptr) {
        if (!exists(unionAB, temp->rollNo))
            unionAB = insert(unionAB, temp->rollNo);
        temp = temp->next;
    }

    temp = B;
    while (temp != nullptr) {
        if (!exists(unionAB, temp->rollNo))
            unionAB = insert(unionAB, temp->rollNo);
        temp = temp->next;
    }

    int count = 0;
    temp = unionAB;
    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }

    return totalStudents - count;
}

int main() {
    Node* setA = nullptr; // Cricket
    Node* setB = nullptr; // Football

    int totalStudents, nA, nB, roll;

    cout << "\nEnter total number of students in class: ";
    cin >> totalStudents;

    cout << "\nEnter number of students who like Cricket: ";
    cin >> nA;
    cout << "\nEnter roll numbers: ";
    for (int i = 0; i < nA; i++) {
        cin >> roll;
        setA = insert(setA, roll);
    }

    cout << "\nEnter number of students who like Football: ";
    cin >> nB;
    cout << "\nEnter roll numbers: ";
    for (int i = 0; i < nB; i++) {
        cin >> roll;
        setB = insert(setB, roll);
    }

    Node* both = intersection(setA, setB);
    Node* either = symmetricDifference(setA, setB);
    int neitherCount = countNeither(setA, setB, totalStudents);

    cout << "\nStudents who like BOTH Cricket & Football: ";
    display(both);

    cout << "\nStudents who like EITHER Cricket OR Football but not both: ";
    display(either);

    cout << "\nNumber of students who like NEITHER Cricket nor Football: " 
         << neitherCount << endl;

    return 0;
}
