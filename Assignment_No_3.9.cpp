#include <iostream>
using namespace std;

#define SIZE 20
#define QSIZE (SIZE/2)

class TwoQueues {
    int arr[SIZE];
    int front1, rear1;
    int front2, rear2;

public:
    TwoQueues() {
        front1 = rear1 = -1;
        front2 = rear2 = QSIZE - 1;   // FIXED start position for Queue 2
    }

    // Queue 1
    void enqueue1(int x) {
        if (rear1 == QSIZE - 1) {
            cout << "Queue 1 Overflow!\n";
            return;
        }
        if (front1 == -1) front1 = 0;
        arr[++rear1] = x;
        cout << "Inserted " << x << " in Queue 1\n";
    }

    void dequeue1() {
        if (front1 == -1) {
            cout << "Queue 1 Underflow!\n";
            return;
        }
        cout << "Deleted: " << arr[front1++] << " from Queue 1\n";
        if (front1 > rear1) front1 = rear1 = -1;
    }

    void display1() {
        if (front1 == -1) {
            cout << "Queue 1 is empty.\n";
            return;
        }
        cout << "Queue 1: ";
        for (int i = front1; i <= rear1; i++) cout << arr[i] << " ";
        cout << endl;
    }

    // Queue 2
    void enqueue2(int x) {
        if (rear2 == SIZE - 1) {
            cout << "Queue 2 Overflow!\n";
            return;
        }
        if (front2 == QSIZE - 1) front2 = QSIZE;
        arr[++rear2] = x;
        cout << "Inserted " << x << " in Queue 2\n";
    }

    void dequeue2() {
        if (front2 == QSIZE - 1) {
            cout << "Queue 2 Underflow!\n";
            return;
        }
        cout << "Deleted: " << arr[front2++] << " from Queue 2\n";
        if (front2 > rear2) front2 = rear2 = QSIZE - 1;
    }

    void display2() {
        if (front2 == QSIZE - 1) {
            cout << "Queue 2 is empty.\n";
            return;
        }
        cout << "Queue 2: ";
        for (int i = front2; i <= rear2; i++) cout << arr[i] << " ";
        cout << endl;
    }
};

int main() {
    TwoQueues q;
    int choice, queueNum, value;

    while (true) {
        cout << "\n--- MULTIPLE QUEUES MENU ---\n";
        cout << "1. Add to Queue\n2. Delete from Queue\n3. Display Queue\n4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 4) break;

        cout << "Enter Queue number (1 or 2): ";
        cin >> queueNum;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                (queueNum == 1) ? q.enqueue1(value) : q.enqueue2(value);
                break;

            case 2:
                (queueNum == 1) ? q.dequeue1() : q.dequeue2();
                break;

            case 3:
                (queueNum == 1) ? q.display1() : q.display2();
                break;

            default:
                cout << "Invalid choice!\n";
        }
    }
    return 0;
}