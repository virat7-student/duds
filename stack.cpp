#include <iostream>
#include <string>
using namespace std;

class Stack {
    int arr[100];
    int top;
public:
    Stack() { top = -1; }
    bool isEmpty() { return top == -1; }
    bool isFull()  { return top == 99; }
    void push(int x) {
        if (isFull()) { cout << "Overflow\n"; return; }
        arr[++top] = x;               // move top up, then store
    }
    int pop() {
        if (isEmpty()) { cout << "Underflow\n"; return -1; }
        return arr[top--];            // return value, then move top down
    }
};

int apply(char op, int a, int b) {    // a = left operand, b = right operand
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    return a / b;                     // '/'
}

int evalPostfix(string s) {
    Stack st;
    for (int i = 0; i < s.length(); i++) {        // LEFT to RIGHT
        char c = s[i];
        if (c >= '0' && c <= '9') st.push(c - '0');
        else {
            int b = st.pop();                      // first pop = RIGHT operand
            int a = st.pop();                      // second pop = LEFT operand
            st.push(apply(c, a, b));
        }
    }
    return st.pop();
}

int evalPrefix(string s) {
    Stack st;
    for (int i = s.length() - 1; i >= 0; i--) {   // RIGHT to LEFT
        char c = s[i];
        if (c >= '0' && c <= '9') st.push(c - '0');
        else {
            int a = st.pop();                      // first pop = LEFT operand
            int b = st.pop();                      // second pop = RIGHT operand
            st.push(apply(c, a, b));
        }
    }
    return st.pop();
}

int main() {
    int choice;
    string s;
    do {
        cout << "\n1.Postfix  2.Prefix  0.Exit: ";
        cin >> choice;
        if (choice == 1) {
            cout << "Enter postfix (e.g. 23*5+): ";
            cin >> s;
            cout << "Result = " << evalPostfix(s) << endl;
        } else if (choice == 2) {
            cout << "Enter prefix (e.g. +*235): ";
            cin >> s;
            cout << "Result = " << evalPrefix(s) << endl;
        }
    } while (choice != 0);
}
