#include <iostream>
#include <stack>
using namespace std;

// Function to check if brackets are matching pair
bool isMatching(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

// Function to check balanced parentheses
bool isBalanced(string s) {
    stack<char> st;

    for (char ch : s) {

        // If opening bracket → push in stack
        if (ch == '(' || ch == '{' || ch == '[') {
            st.push(ch);
        }
        // If closing bracket → check match
        else if (ch == ')' || ch == '}' || ch == ']') {

            // If stack empty → no matching opening
            if (st.empty()) return false;

            // If top does not match → unbalanced
            if (!isMatching(st.top(), ch)) return false;

            st.pop(); // matched → pop opening bracket
        }
    }

    // If stack empty → all matched
    return st.empty();
}

int main() {
    string s;
    cout << "Enter parentheses string: ";
    cin >> s;

    if (isBalanced(s))
        cout << "Balanced\n";
    else
        cout << "Not Balanced\n";

    return 0;
}