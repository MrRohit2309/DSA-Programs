#include <iostream>
using namespace std;

#define SIZE 30          // total array size
#define STACK_COUNT 3    // number of stacks

// Calculate size of each stack segment
#define SEGMENT (SIZE / STACK_COUNT)

int arr[SIZE];                    // the single array
int top[STACK_COUNT];             // top pointers for each stack

// Initialize all stacks
void initialize() {
    for (int i = 0; i < STACK_COUNT; i++)
        top[i] = (i * SEGMENT) - 1;   // top = end of previous segment
}

// Push element x into stack number s (0,1,2)
void push(int s, int x) {
    int start = s * SEGMENT;         // starting index of s-th stack
    int end = start + SEGMENT - 1;   // ending index of s-th stack

    if (top[s] == end) {
        cout << "Stack " << s << " Overflow!\n";
        return;
    }

    arr[++top[s]] = x;
    cout << "Pushed " << x << " into Stack " << s << endl;
}

// Pop from stack number s
void pop(int s) {
    int start = s * SEGMENT;

    if (top[s] < start) {
        cout << "Stack " << s << " Underflow!\n";
        return;
    }

    cout << "Popped: " << arr[top[s]--] << " from Stack " << s << endl;
}

// Display stack number s
void display(int s) {
    int start = s * SEGMENT;

    if (top[s] < start) {
        cout << "Stack " << s << " is empty!\n";
        return;
    }

    cout << "Stack " << s << " elements: ";
    for (int i = start; i <= top[s]; i++)
        cout << arr[i] << " ";
    cout << endl;
}

int main() {
    initialize();

    int choice, stackNum, value;

    while (true) {
        cout << "\n--- MULTIPLE STACK MENU ---\n";
        cout << "1. Push\n2. Pop\n3. Display\n4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 4) break;

        cout << "Enter stack number (0 to " << STACK_COUNT - 1 << "): ";
        cin >> stackNum;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                push(stackNum, value);
                break;

            case 2:
                pop(stackNum);
                break;

            case 3:
                display(stackNum);
                break;

            default:
                cout << "Invalid choice!\n";
        }
    }

    return 0;
}