#include <iostream>
#include <stack>
#include <cctype>
using namespace std;

// Function to return precedence of operators
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Function to show stack
void showStack(stack<char> st) {
    cout << "Stack: ";
    if (st.empty()) { cout << "(empty)"; }
    while (!st.empty()) {
        cout << st.top() << " ";
        st.pop();
    }
    cout << endl;
}

// Convert infix to postfix with step-by-step output
string infixToPostfix(string infix) {
    stack<char> st;
    string postfix = "";

    cout << "\n--- Step by Step Conversion ---\n";

    for (char ch : infix) {
        cout << "\nRead: " << ch << endl;

        if (isalnum(ch)) {                 // operand
            postfix += ch;
            cout << "Added to postfix" << endl;
        }
        else if (ch == '(') {
            st.push(ch);
            cout << "Push '(' to stack" << endl;
        }
        else if (ch == ')') {              // closing bracket
            while (!st.empty() && st.top() != '(') {
                postfix += st.top();
                st.pop();
            }
            st.pop();                      // pop '('
            cout << "Pop operators until '('" << endl;
        }
        else {                             // operator
            while (!st.empty() && precedence(st.top()) >= precedence(ch)) {
                postfix += st.top();
                st.pop();
            }
            st.push(ch);
            cout << "Push operator to stack" << endl;
        }

        cout << "Postfix: " << postfix << endl;
        showStack(st);
    }

    // pop remaining operators
    while (!st.empty()) {
        postfix += st.top();
        st.pop();
    }

    cout << "\nPop remaining operators.\n";
    return postfix;
}

int main() {
    string infix;
    cout << "Enter infix expression: ";
    cin >> infix;

    string postfix = infixToPostfix(infix);
    cout << "\nFinal Postfix expression: " << postfix << endl;

    return 0;
}
