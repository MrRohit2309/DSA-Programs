#include <iostream>
#include <queue>
#include <string>
using namespace std;

int main() {
    queue<string> passengers;
    int choice;
    string name;

    while (true) {
        cout << "\n--- TICKET AGENT QUEUE SYSTEM ---\n";
        cout << "1. Add Passenger (Enqueue)\n";
        cout << "2. Show Passenger at Front\n";
        cout << "3. Serve Passenger (Dequeue)\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(); // clear buffer before getline

        switch (choice) {

            case 1:
                cout << "Enter passenger name: ";
                getline(cin, name);   // allow full names
                passengers.push(name);
                cout << "Passenger " << name << " added to the queue.\n";
                break;

            case 2:
                if (passengers.empty()) {
                    cout << "Queue is empty. No passenger at front.\n";
                } else {
                    cout << "Passenger at front: " << passengers.front() << endl;
                }
                break;

            case 3:
                if (passengers.empty()) {
                    cout << "No passengers to serve (queue empty).\n";
                } else {
                    cout << "Serving passenger: " << passengers.front() << endl;
                    passengers.pop();
                }
                break;

            case 4:
                cout << "\nProgram terminated.\n";
                cout << "Passengers left in queue: " << passengers.size() << endl;
                return 0;

            default:
                cout << "Invalid choice! Please try again.\n";
        }
    }
}
