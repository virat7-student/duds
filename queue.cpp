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
