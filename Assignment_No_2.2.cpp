/* Aim: - The ticket reservation system for Galaxy Multiplex is to be implemented using a C++ program. The multiplex has 8 rows, with 8 seats in each row. A doubly circular linked list will be used to track the availability of seats in each row.Initially, assume that some seats are randomly booked. An array will store head pointers for each row’s linked list.The system should support the following operations:
a) Display the current list of available seats.
b) Book one or more seats as per customer request.
c) Cancel an existing booking when requested.
*/

#include <iostream>
using namespace std;

// Node class represents a seat
class Node {
public:
    int seatNo;       // Seat number in a row
    bool booked;      // true if booked, false if available
    Node* next;       // next seat in the row
    Node* prev;       // previous seat in the row

    Node(int s) {
        seatNo = s;
        booked = false;  // initially available
        next = prev = NULL;
    }
};

// Class for Multiplex System
class Multiplex {
    Node* head[8]; // array of head pointers for 8 rows

public:
    Multiplex() {
        // Initialize 8 circular doubly linked lists (rows)
        for (int i = 0; i < 8; i++) {
            head[i] = NULL;
            createRow(i);
        }
    }

    // Create a row of 8 seats (doubly circular linked list)
    void createRow(int row) {
        Node* last = NULL;

        for (int i = 1; i <= 8; i++) {
            Node* newNode = new Node(i);

            if (head[row] == NULL) {
                head[row] = newNode;
                newNode->next = newNode;
                newNode->prev = newNode;
                last = newNode;
            } else {
                newNode->next = head[row];
                newNode->prev = last;
                last->next = newNode;
                head[row]->prev = newNode;
                last = newNode;
            }
        }
    }

    // Display seats (booked or available)
    void displaySeats() {
        cout << "\n======= Galaxy Multiplex Seating =======\n";
        cout << "(X = Booked, O = Available)\n\n";

        for (int i = 0; i < 8; i++) {
            cout << "Row " << (i + 1) << ": ";
            Node* temp = head[i];
            if (!temp) continue;

            do {
                cout << (temp->booked ? "[X]" : "[O]") << " ";
                temp = temp->next;
            } while (temp != head[i]);

            cout << endl;
        }
    }

    // Book seats for a row
    void bookSeats() {
        int row, seat;
        cout << "\nEnter Row number (1-8): ";
        cin >> row;

        if (row < 1 || row > 8) {
            cout << "Invalid row!\n";
            return;
        }

        char more;
        do {
            cout << "Enter Seat number (1-8) to book: ";
            cin >> seat;

            Node* temp = head[row - 1];
            for (int i = 1; i < seat; i++)
                temp = temp->next;

            if (temp->booked)
                cout << "Seat already booked!\n";
            else {
                temp->booked = true;
                cout << "Seat " << seat << " booked successfully!\n";
            }

            cout << "Book another seat in same row? (y/n): ";
            cin >> more;

        } while (more == 'y' || more == 'Y');
    }

    // Cancel a booked seat
    void cancelBooking() {
        int row, seat;
        cout << "\nEnter Row number (1-8): ";
        cin >> row;

        if (row < 1 || row > 8) {
            cout << "Invalid row!\n";
            return;
        }

        cout << "Enter Seat number (1-8) to cancel: ";
        cin >> seat;

        Node* temp = head[row - 1];
        for (int i = 1; i < seat; i++)
            temp = temp->next;

        if (!temp->booked)
            cout << "Seat is not booked!\n";
        else {
            temp->booked = false;
            cout << "Booking for seat " << seat << " cancelled!\n";
        }
    }

    // Randomly mark some seats booked at start
    void initializeRandomBookings() {
        srand(time(0));

        for (int i = 0; i < 8; i++) {
            int randomBookings = rand() % 5; // random 0–4 seats per row
            Node* temp = head[i];

            for (int j = 0; j < randomBookings; j++) {
                int s = (rand() % 8) + 1;
                Node* ptr = head[i];
                for (int k = 1; k < s; k++)
                    ptr = ptr->next;
                ptr->booked = true;
            }
        }
    }
};

// Main Function
int main() {
    Multiplex galaxy;
    galaxy.initializeRandomBookings();

    int choice;

    do {
        cout << "\n===== Galaxy Multiplex Ticket System =====";
        cout << "\n1. Display Seats";
        cout << "\n2. Book Seats";
        cout << "\n3. Cancel Booking";
        cout << "\n0. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            galaxy.displaySeats();
            break;
        case 2:
            galaxy.bookSeats();
            break;
        case 3:
            galaxy.cancelBooking();
            break;
        case 0:
            cout << "Exiting system...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
