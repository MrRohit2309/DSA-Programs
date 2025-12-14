#include <iostream>
#include <string>
using namespace std;

struct Node {
    string customerName;
    Node* next;
};

class CallQueue {
    Node* front;
    Node* rear;

public:
    CallQueue() {
        front = rear = NULL;
    }

    // Enqueue operation
    void enqueue(string name) {
        Node* newNode = new Node{name, NULL};

        if (rear == NULL) {   // first customer
            front = rear = newNode;
            cout << "Call from " << name << " added to the queue.\n";
            return;
        }

        rear->next = newNode;
        rear = newNode;
        cout << "Call from " << name << " added to the queue.\n";
    }

    // Dequeue operation
    void dequeue() {
        if (front == NULL) {
            cout << "No calls waiting. Agents are idle.\n";
            return;
        }

        Node* temp = front;
        cout << "Attending call of: " << front->customerName << endl;

        front = front->next;

        if (front == NULL)
            rear = NULL;

        delete temp;
    }

    // Display queue
    void display() {
        if (front == NULL) {
            cout << "No customers in queue.\n";
            return;
        }

        Node* temp = front;
        cout << "Calls waiting: ";
        while (temp != NULL) {
            cout << temp->customerName << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }
};

int main() {
    CallQueue cq;
    int choice;
    string name;

    while (true) {
        cout << "\n--- CALL CENTER SYSTEM ---\n";
        cout << "1. Add Customer Call (Enqueue)\n";
        cout << "2. Attend Next Call (Dequeue)\n";
        cout << "3. Display Waiting Calls\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Enter customer name: ";
                getline(cin, name);
                cq.enqueue(name);
                break;

            case 2:
                cq.dequeue();
                break;

            case 3:
                cq.display();
                break;

            case 4:
                cout << "System shutting down...\n";
                return 0;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    }
}