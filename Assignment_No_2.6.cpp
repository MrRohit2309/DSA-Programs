/* Aim: -  Write a C++ program to implement a Set using a Generalized Linked List (GLL).     For example:
Let S = { p, q, {r, s, t, {}, {u, v}, w, x, {y, z}, a1, b1} }
Store this structure using a Generalized Linked List and display the elements in correct set notation format.
*/

#include <iostream>
#include <string>
using namespace std;

// Node structure for GLL
struct GLLNode {
    bool isAtom;        // true if atom, false if sublist
    string data;        // valid if isAtom = true
    GLLNode* next;
    GLLNode* down;      // points to sublist if isAtom = false
};

// Function to create a new atom node
GLLNode* createAtom(string val) {
    GLLNode* node = new GLLNode;
    node->isAtom = true;
    node->data = val;
    node->next = node->down = nullptr;
    return node;
}

// Function to create a sublist node
GLLNode* createList(GLLNode* sublist) {
    GLLNode* node = new GLLNode;
    node->isAtom = false;
    node->down = sublist;
    node->next = nullptr;
    return node;
}

// Display GLL in set notation
void displayGLL(GLLNode* head) {
    cout << "{ ";
    while (head) {
        if (head->isAtom) {
            cout << head->data << " ";
        } else {
            displayGLL(head->down);
        }
        head = head->next;
    }
    cout << "}";
}

int main() {
    // Constructing the example set: S = { p, q, {r, s, t, {}, {u, v}, w, x, {y, z}, a1, b1} }

    // Sub-sublist {u, v}
    GLLNode* uv = createAtom("u");
    uv->next = createAtom("v");
    GLLNode* uvList = createList(uv);

    // Sub-sublist {y, z}
    GLLNode* yz = createAtom("y");
    yz->next = createAtom("z");
    GLLNode* yzList = createList(yz);

    // Inner sublist
    GLLNode* inner = createAtom("r");
    inner->next = createAtom("s");
    inner->next->next = createAtom("t");
    inner->next->next->next = createList(nullptr); // {}
    inner->next->next->next->next = uvList;
    inner->next->next->next->next->next = createAtom("w");
    inner->next->next->next->next->next->next = createAtom("x");
    inner->next->next->next->next->next->next->next = yzList;
    inner->next->next->next->next->next->next->next->next = createAtom("a1");
    inner->next->next->next->next->next->next->next->next->next = createAtom("b1");
    GLLNode* innerList = createList(inner);

    // Outer list
    GLLNode* S = createAtom("p");
    S->next = createAtom("q");
    S->next->next = innerList;

    cout << "The generalized linked list representation of S: ";
    displayGLL(S);
    cout << endl;

    return 0;
}