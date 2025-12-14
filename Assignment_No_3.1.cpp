// Aim: - WAP to build a simple stock price tracker that keeps a history of daily stock prices entered by the user. To allow users to go back and view or remove the most recent price, implement a stack using a linked list to store these integer prices.
// Implement the following operations:
// 1.	record(price) – Add a new stock price (an integer) to the stack.
// 2.	remove() – Remove and return the most recent price (top of the stack).
// 3.	latest() – Return the most recent stock price without removing it.
// 4.	isEmpty() – Check if there are no prices recorded.

#include <iostream>
using namespace std;

// Node structure for linked list
struct Node {
    int price;
    Node* next;
};

// Stack class to manage stock prices
class StockPriceTracker {
private:
    Node* top;  // pointer to top of the stack

public:
    // Constructor
    StockPriceTracker() {
        top = nullptr;
    }

    // 1. record(price): Add a new stock price
    void record(int price) {
        Node* newNode = new Node();
        newNode->price = price;
        newNode->next = top;
        top = newNode;
        cout << "Recorded price: " << price << endl;
    }

    // 2. remove(): Remove and return the most recent price
    int remove() {
        if (isEmpty()) {
            cout << "No prices to remove (stack is empty)!" << endl;
            return -1;
        }
        int removedPrice = top->price;
        Node* temp = top;
        top = top->next;
        delete temp;
        cout << "Removed latest price: " << removedPrice << endl;
        return removedPrice;
    }

    // 3. latest(): Return the most recent stock price without removing it
    int latest() {
        if (isEmpty()) {
            cout << "No prices recorded yet!" << endl;
            return -1;
        }
        cout << "Latest price: " << top->price << endl;
        return top->price;
    }

    // 4. isEmpty(): Check if there are no prices recorded
    bool isEmpty() {
        return top == nullptr;
    }

    // Display all recorded prices (for user clarity)
    void display() {
        if (isEmpty()) {
            cout << "No stock prices recorded." << endl;
            return;
        }
        cout << "Stock Price History (latest → oldest): ";
        Node* temp = top;
        while (temp != nullptr) {
            cout << temp->price << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    // Destructor to clean up memory
    ~StockPriceTracker() {
        while (!isEmpty()) {
            remove();
        }
    }
};

// Main function
int main() {
    StockPriceTracker tracker;
    int choice, price;

    cout << "\n--- Stock Price Tracker ---\n";
    do {
        cout << "\n1. Record new price\n2. Remove latest price\n3. View latest price\n4. Check if empty\n5. Display all prices\n6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter price to record: ";
            cin >> price;
            tracker.record(price);
            break;

        case 2:
            tracker.remove();
            break;

        case 3:
            tracker.latest();
            break;

        case 4:
            if (tracker.isEmpty())
                cout << "No prices recorded yet." << endl;
            else
                cout << "Prices are recorded." << endl;
            break;

        case 5:
            tracker.display();
            break;

        case 6:
            cout << "Exiting program..." << endl;
            break;

        default:
            cout << "Invalid choice! Try again." << endl;
        }
    } while (choice != 6);

    return 0;
}
