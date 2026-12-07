#include <iostream>          // Include iostream
using namespace std;         // Standard namespace

#define MAX 100              // Max size

class Queue {                // Array-based Queue
private:
    int arr[MAX];            // Array storage
    int front, rear;         // Front and rear indices
public:
    Queue() {                // Constructor
        front = 0;           // Initialize front to 0
        rear = -1;           // Initialize rear to -1
    }

    bool isEmpty() {         // Check empty
        return front > rear; // Empty if front passed rear
    }

    bool isFull() {          // Check full
        return rear == MAX - 1; // Full if rear reached max
    }

    void enqueue(int x) {    // Enqueue operation
        if (isFull()) {      // If full
            cout << "Queue Overflow\n"; // Print message
            return;
        }
        arr[++rear] = x;     // Increment rear and insert
    }

    int dequeue() {          // Dequeue operation
        if (isEmpty()) {     // If empty
            cout << "Queue Underflow\n"; // Print message
            return -1;
        }
        return arr[front++]; // Return front and increment
    }

    int size() {             // Return current size
        return rear - front + 1; // Compute size
    }
};

class StackUsingQueues {     // Stack using two queues
private:
    Queue q1, q2;            // Two queues
public:
    void push(int x) {       // Push operation
        q2.enqueue(x);       // Enqueue new element into q2
        while (!q1.isEmpty()) { // Move all elements from q1 to q2
            q2.enqueue(q1.dequeue());
        }
        swap(q1, q2);        // Swap q1 and q2 (q1 now has new element at front)
    }

    int pop() {              // Pop operation
        if (q1.isEmpty()) {  // If empty
            cout << "Stack is empty\n"; // Print message
            return -1;
        }
        return q1.dequeue(); // Dequeue front of q1 (top of stack)
    }

    int top() {              // Peek top
        if (q1.isEmpty()) return -1; // Return -1 if empty
        int val = q1.dequeue(); // Temporarily remove front
        q1.enqueue(val);     // Not used for peek here - see alternative below
        return val;          // Return value
    }
};

int main() {                 // Main function
    StackUsingQueues s;      // Create stack
    s.push(1);               // Push 1
    s.push(2);               // Push 2
    s.push(3);               // Push 3
    cout << "Popped: " << s.pop() << "\n"; // Pop (3)
    cout << "Popped: " << s.pop() << "\n"; // Pop (2)
    s.push(4);               // Push 4
    cout << "Popped: " << s.pop() << "\n"; // Pop (4)
    cout << "Popped: " << s.pop() << "\n"; // Pop (1)
    return 0;
}
