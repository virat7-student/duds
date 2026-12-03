/*SLL*/
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *next;
    Node(int x) { data = x; next = nullptr; }
};

class SLL {
    Node *head = nullptr;
public:
    void insertBeg(int x) {
        Node *n = new Node(x);
        n->next = head;
        head = n;
    }

    void insertAt(int x, int i) {
        if (i < 1) { cout << "Invalid position\n"; return; }
        if (i == 1) { insertBeg(x); return; }
        Node *t = head;
        for (int k = 1; k < i - 1 && t; k++) t = t->next;
        if (!t) { cout << "Invalid position\n"; return; }
        Node *n = new Node(x);
        n->next = t->next;
        t->next = n;
    }

    void removeBeg() {
        if (!head) { cout << "Empty\n"; return; }
        Node *t = head;
        head = head->next;
        delete t;
    }

    void removeAt(int i) {
        if (!head) { cout << "Empty\n"; return; }
        if (i < 1) { cout << "Invalid position\n"; return; }
        if (i == 1) { removeBeg(); return; }
        Node *t = head;
        for (int k = 1; k < i - 1 && t; k++) t = t->next;
        if (!t || !t->next) { cout << "Invalid position\n"; return; }
        Node *d = t->next;
        t->next = d->next;
        delete d;
    }

    Node* search(int x) {
        for (Node *t = head; t; t = t->next)
            if (t->data == x) return t;
        return nullptr;
    }

    void display() {
        if (!head) { cout << "Empty\n"; return; }
        for (Node *t = head; t; t = t->next) cout << t->data << " ";
        cout << endl;
    }
};

int main() {
    SLL l;
    int ch, x, i;
    do {
        cout << "\n1.InsertBeg 2.InsertAt 3.RemoveBeg 4.RemoveAt 5.Search 6.Display 0.Exit: ";
        cin >> ch;
        switch (ch) {
            case 1: cout << "Value: "; cin >> x; l.insertBeg(x); break;
            case 2: cout << "Value and position: "; cin >> x >> i; l.insertAt(x, i); break;
            case 3: l.removeBeg(); break;
            case 4: cout << "Position: "; cin >> i; l.removeAt(i); break;
            case 5: cout << "Value: "; cin >> x;
                    cout << (l.search(x) ? "Found" : "Not found") << endl; break;
            case 6: l.display(); break;
        }
    } while (ch != 0);
}


/*DLL*/
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *prev, *next;
    Node(int x) { data = x; prev = next = nullptr; }
};

class DLL {
    Node *head = nullptr, *tail = nullptr;
public:
    void insertBeg(int x) {
        Node *n = new Node(x);
        n->next = head;
        if (head) head->prev = n; else tail = n;
        head = n;
    }

    void insertEnd(int x) {
        Node *n = new Node(x);
        n->prev = tail;
        if (tail) tail->next = n; else head = n;
        tail = n;
    }

    void removeBeg() {
        if (!head) { cout << "Empty\n"; return; }
        Node *t = head;
        head = head->next;
        if (head) head->prev = nullptr; else tail = nullptr;
        delete t;
    }

    void removeEnd() {
        if (!tail) { cout << "Empty\n"; return; }
        Node *t = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr; else head = nullptr;
        delete t;
    }

    void display() {
        if (!head) { cout << "Empty\n"; return; }
        for (Node *t = head; t; t = t->next) cout << t->data << " ";
        cout << endl;
    }
};

int main() {
    DLL l;
    int ch, x;
    do {
        cout << "\n1.InsertBeg 2.InsertEnd 3.RemoveBeg 4.RemoveEnd 5.Display 0.Exit: ";
        cin >> ch;
        switch (ch) {
            case 1: cout << "Value: "; cin >> x; l.insertBeg(x); break;
            case 2: cout << "Value: "; cin >> x; l.insertEnd(x); break;
            case 3: l.removeBeg(); break;
            case 4: l.removeEnd(); break;
            case 5: l.display(); break;
        }
    } while (ch != 0);
}


/*CLL*/

#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *next;
    Node(int x) { data = x; next = nullptr; }
};

class CLL {
    Node *last = nullptr;
public:
    void insert(int x) {
        Node *n = new Node(x);
        if (!last) { last = n; n->next = n; }
        else { n->next = last->next; last->next = n; last = n; }
    }

    void removeX(int x) {
        if (!last) { cout << "Empty\n"; return; }
        Node *p = last, *c = last->next;
        do {
            if (c->data == x) {
                if (c == p) last = nullptr;
                else {
                    p->next = c->next;
                    if (c == last) last = p;
                }
                delete c;
                return;
            }
            p = c; c = c->next;
        } while (p != last);
        cout << "Not found\n";
    }

    Node* search(int x) {
        if (!last) return nullptr;
        Node *t = last->next;
        do {
            if (t->data == x) return t;
            t = t->next;
        } while (t != last->next);
        return nullptr;
    }

    void display() {
        if (!last) { cout << "Empty\n"; return; }
        Node *t = last->next;
        do { cout << t->data << " "; t = t->next; } while (t != last->next);
        cout << endl;
    }
};

int main() {
    CLL l;
    int ch, x;
    do {
        cout << "\n1.Insert 2.Remove 3.Search 4.Display 0.Exit: ";
        cin >> ch;
        switch (ch) {
            case 1: cout << "Value: "; cin >> x; l.insert(x); break;
            case 2: cout << "Value: "; cin >> x; l.removeX(x); break;
            case 3: cout << "Value: "; cin >> x;
                    cout << (l.search(x) ? "Found" : "Not found") << endl; break;
            case 4: l.display(); break;
        }
    } while (ch != 0);
}


/*Stack*/
#include <iostream>
using namespace std;

const int SIZE = 5;

class Queue {
    int arr[SIZE];
    int front = 0, rear = -1, count = 0;
public:
    bool isEmpty() { return count == 0; }
    bool isFull()  { return count == SIZE; }

    void enqueue(int x) {
        if (isFull()) { cout << "Queue full\n"; return; }
        rear = (rear + 1) % SIZE;
        arr[rear] = x;
        count++;
    }

    int dequeue() {
        if (isEmpty()) { cout << "Queue empty\n"; return -1; }
        int x = arr[front];
        front = (front + 1) % SIZE;
        count--;
        return x;
    }

    void display() {
        if (isEmpty()) { cout << "Queue empty\n"; return; }
        int j = front;
        for (int i = 0; i < count; i++) {
            cout << arr[j] << " ";
            j = (j + 1) % SIZE;
        }
        cout << endl;
    }
};

int main() {
    Queue q;
    int ch, x;
    do {
        cout << "\n1.Enqueue 2.Dequeue 3.Display 0.Exit: ";
        cin >> ch;
        if (ch == 1) {
            cout << "Value: ";
            cin >> x;
            q.enqueue(x);
        }
        else if (ch == 2) {
            x = q.dequeue();
            if (x != -1) cout << "Removed " << x << endl;
        }
        else if (ch == 3) q.display();
    } while (ch != 0);
    return 0;
}

/*Queue*/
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
