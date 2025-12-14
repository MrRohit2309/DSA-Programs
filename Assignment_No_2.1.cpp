#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int prn;
    string name;
    Node* next;

    Node(int p, string n) {
        prn = p;
        name = n;
        next = nullptr;
    }
};

class Club {
    Node* head;
public:
    Club() {
        head = nullptr;
    }

    void addPresident(int prn, string name) {
        Node* newNode = new Node(prn, name);
        newNode->next = head;
        head = newNode;
    }

    void addSecretary(int prn, string name) {
        Node* newNode = new Node(prn, name);
        if (!head) { head = newNode; return; }
        Node* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = newNode;
    }

    void addMember(int afterPRN, int prn, string name) {
        Node* temp = head;
        while (temp && temp->prn != afterPRN)
            temp = temp->next;
        if (!temp) { cout << "Given PRN not found!\n"; return; }

        Node* newNode = new Node(prn, name);
        newNode->next = temp->next;
        temp->next = newNode;
    }

    void deleteMember(int prn) {
        if (!head) { cout << "List empty!\n"; return; }

        if (head->prn == prn) {
            Node* del = head;
            head = head->next;
            delete del;
            cout << "President removed.\n";
            return;
        }

        Node* temp = head;
        while (temp->next && temp->next->prn != prn)
            temp = temp->next;

        if (!temp->next) { cout << "Member not found!\n"; return; }

        Node* del = temp->next;
        temp->next = temp->next->next;
        delete del;
        cout << "Member removed.\n";
    }

    void display() {
        if (!head) { cout << "No members.\n"; return; }
        Node* temp = head;
        cout << "\nClub Members:\n";
        while (temp) {
            cout << "[PRN: " << temp->prn << ", Name: " << temp->name << "] -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }

    int countMembers() {
        int count = 0;
        Node* temp = head;
        while (temp) { count++; temp = temp->next; }
        return count;
    }

    void search(int prn) {
        Node* temp = head;
        while (temp) {
            if (temp->prn == prn) {
                cout << "Member Found: " << temp->name << " (PRN: " << prn << ")\n";
                return;
            }
            temp = temp->next;
        }
        cout << "Member not found!\n";
    }

    void reverse() {
        Node* prev = nullptr, * curr = head, * next = nullptr;
        while (curr) {
            next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }
        head = prev;
    }

    void sortByPRN() {
        if (!head || !head->next) return;
        for (Node* i = head; i->next; i = i->next)
            for (Node* j = i->next; j; j = j->next)
                if (i->prn > j->prn) {
                    swap(i->prn, j->prn);
                    swap(i->name, j->name);
                }
    }

    void concatenate(Club& c2) {
        if (!head) { head = c2.head; return; }
        Node* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = c2.head;
        c2.head = nullptr;
    }
};

int main() {
    Club divA, divB;
    int choice, prn, afterPRN;
    string name;

    while (true) {
        cout << "\n=========== Vertex Club Menu ===========";
        cout << "\n1. Add President\n2. Add Secretary\n3. Add Member\n4. Delete Member\n5. Display Members";
        cout << "\n6. Count Members\n7. Search Member\n8. Reverse List\n9. Sort by PRN";
        cout << "\n10. Concatenate Divisions\n11. Exit\nEnter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            cout << "Enter PRN & Name: ";
            cin >> prn;
            cin.ignore();
            getline(cin, name);
            divA.addPresident(prn, name);
            break;
        case 2:
            cout << "Enter PRN & Name: ";
            cin >> prn;
            cin.ignore();
            getline(cin, name);
            divA.addSecretary(prn, name);
            break;
        case 3:
            cout << "Enter PRN after which to add: ";
            cin >> afterPRN;
            cout << "Enter New Member PRN & Name: ";
            cin >> prn;
            cin.ignore();
            getline(cin, name);
            divA.addMember(afterPRN, prn, name);
            break;
        case 4:
            cout << "Enter PRN to delete: ";
            cin >> prn;
            divA.deleteMember(prn);
            break;
        case 5:
            divA.display();
            break;
        case 6:
            cout << "Total Members: " << divA.countMembers() << endl;
            break;
        case 7:
            cout << "Enter PRN to search: ";
            cin >> prn;
            divA.search(prn);
            break;
        case 8:
            divA.reverse();
            cout << "Reversed List:\n";
            divA.display();
            break;
        case 9:
            divA.sortByPRN();
            cout << "Sorted List:\n";
            divA.display();
            break;
        case 10:
            cout << "Enter Division B members (PRN & Name) type -1 to stop:\n";
            while (true) {
                cin >> prn;
                if (prn == -1) break;
                cin.ignore();
                getline(cin, name);
                divB.addSecretary(prn, name);
            }
            divA.concatenate(divB);
            break;
        case 11:
            return 0;
        default:
            cout << "Invalid choice!\n";
        }
    }
}
