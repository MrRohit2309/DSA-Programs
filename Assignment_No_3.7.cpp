#include <iostream>
using namespace std;

#define MAX 5     // maximum number of pizza orders (you can change this)

class CircularQueue {
    int orders[MAX];
    int front, rear;

public:
    CircularQueue() {
        front = -1;
        rear = -1;
    }

    bool isFull() {
        return (front == (rear + 1) % MAX);
    }

    bool isEmpty() {
        return (front == -1);
    }

    // Add order (enqueue)
    void placeOrder(int orderID) {
        if (isFull()) {
            cout << "Order cannot be placed. QUEUE FULL!\n";
            return;
        }
        if (isEmpty()) {
            front = 0;
        }
        rear = (rear + 1) % MAX;
        orders[rear] = orderID;

        cout << "Order " << orderID << " placed successfully.\n";
    }

    // Serve order (dequeue)
    void serveOrder() {
        if (isEmpty()) {
            cout << "No orders to serve. QUEUE EMPTY!\n";
            return;
        }

        cout << "Serving Order: " << orders[front] << endl;

        if (front == rear) { 
            // only one order
            front = rear = -1;
        } else {
            front = (front + 1) % MAX;
        }
    }

    // Display current queue
    void display() {
        if (isEmpty()) {
            cout << "No pending orders.\n";
            return;
        }

        cout << "Pending Orders: ";
        int i = front;
        while (true) {
            cout << orders[i] << " ";
            if (i == rear) break;
            i = (i + 1) % MAX;
        }
        cout << endl;
    }
};

int main() {
    CircularQueue q;
    int choice, id;

    while (true) {
        cout << "\n--- PIZZA PARLOUR SYSTEM ---\n";
        cout << "1. Place Order\n";
        cout << "2. Serve Order\n";
        cout << "3. Display Orders\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Order ID: ";
                cin >> id;
                q.placeOrder(id);
                break;

            case 2:
                q.serveOrder();
                break;

            case 3:
                q.display();
                break;

            case 4:
                cout << "Exiting system...\n";
                return 0;

            default:
                cout << "Invalid choice.\n";
        }
    }
}