#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    string startTime;
    string endTime;
    bool booked;
    Node* next;

    Node(string s, string e) {
        startTime = s;
        endTime = e;
        booked = false;
        next = NULL;
    }
};

class AppointmentList {
    Node* head;

    // Helper function to normalize time format
    string formatTime(string t) {
        if (t.length() == 1) return "0" + t + ":00";     // 9 → 09:00
        if (t.length() == 4) return "0" + t;             // 9:00 → 09:00
        if (t.length() == 2) return t + ":00";           // 10 → 10:00
        return t;                                        // leave as-is if already correct
    }

public:
    AppointmentList() { head = NULL; }

    void addSlot(string s, string e) {
        Node* newNode = new Node(s, e);
        if (head == NULL)
            head = newNode;
        else {
            Node* temp = head;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newNode;
        }
    }

    void display() {
        Node* temp = head;
        cout << "\nAvailable Appointment Slots:\n";
        while (temp != NULL) {
            cout << temp->startTime << " - " << temp->endTime << " : "
                 << (temp->booked ? "BOOKED" : "AVAILABLE") << endl;
            temp = temp->next;
        }
    }

    void book() {
        string s;
        cout << "Enter Start Time to book (e.g., 10:00 or 9 or 9:00): ";
        cin >> s;
        s = formatTime(s); // normalize formatting

        Node* temp = head;
        while (temp != NULL) {
            if (temp->startTime == s) {
                if (!temp->booked) {
                    temp->booked = true;
                    cout << "Appointment booked from " << temp->startTime
                         << " to " << temp->endTime << endl;
                } else {
                    cout << "Slot already booked!\n";
                }
                return;
            }
            temp = temp->next;
        }
        cout << "Invalid time slot!\n";
    }

    void cancel() {
        string s;
        cout << "Enter Start Time to cancel (e.g., 10:00 or 9 or 9:00): ";
        cin >> s;
        s = formatTime(s);

        Node* temp = head;
        while (temp != NULL) {
            if (temp->startTime == s) {
                if (temp->booked) {
                    temp->booked = false;
                    cout << "Appointment cancelled.\n";
                } else {
                    cout << "This slot is not booked.\n";
                }
                return;
            }
            temp = temp->next;
        }
        cout << "Invalid slot!\n";
    }

    void sortByData() {
        if (!head || !head->next) return;

        for (Node* i = head; i != NULL; i = i->next)
            for (Node* j = i->next; j != NULL; j = j->next)
                if (i->startTime > j->startTime) {
                    swap(i->startTime, j->startTime);
                    swap(i->endTime, j->endTime);
                    swap(i->booked, j->booked);
                }

        cout << "List sorted by swapping data.\n";
    }

    void sortByPointer() {
        if (!head || !head->next) return;
        bool swapped;

        do {
            swapped = false;
            Node* prev = NULL;
            Node* curr = head;

            while (curr->next != NULL) {
                if (curr->startTime > curr->next->startTime) {
                    Node* nxt = curr->next;
                    curr->next = nxt->next;
                    nxt->next = curr;

                    if (prev == NULL)
                        head = nxt;
                    else
                        prev->next = nxt;

                    swapped = true;
                    prev = nxt;
                } else {
                    prev = curr;
                    curr = curr->next;
                }
            }
        } while (swapped);

        cout << "List sorted by pointer manipulation.\n";
    }
};

int main() {
    AppointmentList list;

    // Default Slots
    list.addSlot("09:00", "09:30");
    list.addSlot("09:30", "10:00");
    list.addSlot("10:00", "10:30");
    list.addSlot("10:30", "11:00");
    list.addSlot("11:00", "11:30");
    list.addSlot("11:30", "12:00");

    int ch;

    do {
        cout << "\n--- Appointment Scheduler ---\n";
        cout << "1. Display Slots\n2. Book Appointment\n3. Cancel Appointment\n";
        cout << "4. Sort by Data\n5. Sort by Pointers\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch) {
        case 1: list.display(); break;
        case 2: list.book(); break;
        case 3: list.cancel(); break;
        case 4: list.sortByData(); break;
        case 5: list.sortByPointer(); break;
        case 0: cout << "Goodbye!\n"; break;
        default: cout << "Invalid choice! Try again.\n";
        }
    } while (ch != 0);

    return 0;
}
