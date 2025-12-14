#include <iostream>
#include <stack>
using namespace std;

// Function to evaluate postfix expression
int evaluatePostfix(string exp) {
    stack<int> st;

    for (char ch : exp) {

        // If operand → push it
        if (isdigit(ch)) {
            st.push(ch - '0');
        }
        else {
            int val2 = st.top(); st.pop();   // second operand
            int val1 = st.top(); st.pop();   // first operand

            switch (ch) {
                case '+': st.push(val1 + val2); break;
                case '-': st.push(val1 - val2); break;
                case '*': st.push(val1 * val2); break;
                case '/': st.push(val1 / val2); break;
            }
        }
    }

    return st.top();
}

int main() {
    string exp;

    cout << "Enter postfix expression: ";
    cin >> exp;

    cout << "Result: " << evaluatePostfix(exp) << endl;

    return 0;
}
