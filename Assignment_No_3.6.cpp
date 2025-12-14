#include <iostream>
#include <queue>
#include <string>
using namespace std;

struct Patient {
    string name;
    int age;
};

int main() {
    queue<Patient> patientQueue;
    int choice, age;
    string name;

    while (true) {
        cout << "\n--- MEDICAL CLINIC SYSTEM ---\n";
        cout << "1. Patient Check-In\n";
        cout << "2. Assign Patient to Doctor\n";
        cout << "3. Display Waiting Patients\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 4) {
            cout << "Exiting system...\n";
            break;
        }

        switch (choice) {
            case 1: {
                cin.ignore(); // <----------- only here!
                Patient p;
                cout << "Enter patient name: ";
                getline(cin, p.name);

                cout << "Enter age: ";
                cin >> p.age;

                patientQueue.push(p);
                cout << "Patient " << p.name << " checked in successfully.\n";
                break;
            }

            case 2: {
                if (patientQueue.empty()) {
                    cout << "No patients waiting.\n";
                } else {
                    Patient p = patientQueue.front();
                    patientQueue.pop();
                    cout << "Assigning patient " << p.name << " (Age " << p.age << ") to doctor.\n";
                }
                break;
            }

            case 3: {
                if (patientQueue.empty()) {
                    cout << "No patients in the queue.\n";
                } else {
                    cout << "\nPatients waiting:\n";
                    queue<Patient> temp = patientQueue;
                    int i = 1;
                    while (!temp.empty()) {
                        Patient p = temp.front();
                        temp.pop();
                        cout << i++ << ". " << p.name << " (Age " << p.age << ")\n";
                    }
                }
                break;
            }

            default:
                cout << "Invalid choice! Try again.\n";
        }
    }

    return 0;
}