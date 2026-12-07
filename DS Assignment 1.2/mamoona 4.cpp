#include <iostream>          // Include iostream
using namespace std;         // Standard namespace

class Node {                 // Node class for linked queue
public:
    int data;                // Data
    Node* next;              // Next pointer
    Node(int v) { data = v; next = nullptr; } // Constructor
};

class Queue {                // Linked-list based queue
private:
    Node* front;             // Pointer to front
    Node* rear;              // Pointer to rear
public:
    Queue() {                // Constructor
        front = nullptr;     // Initialize front
        rear = nullptr;      // Initialize rear
    }

    bool isEmpty() {         // Check empty
        return front == nullptr; // True if front is null
    }

    void enqueue(int x) {    // Enqueue operation
        Node* newNode = new Node(x); // Create new node
        if (rear == nullptr) { // If queue empty
            front = rear = newNode; // Both point to new node
            return;
        }
        rear->next = newNode; // Link rear to new node
        rear = newNode;       // Update rear
    }

    int dequeue() {          // Dequeue operation
        if (isEmpty()) {     // If empty
            cout << "Queue is empty\n"; // Print message
            return -1;
        }
        int val = front->data; // Store front data
        Node* temp = front;    // Store temp pointer
        front = front->next;   // Move front forward
        if (front == nullptr) rear = nullptr; // If queue became empty, reset rear
        delete temp;           // Delete old front
        return val;            // Return value
    }
};

class StackUsingQueues {     // Stack using two linked queues
private:
    Queue q1, q2;            // Two queues
public:
    void push(int x) {       // Push operation
        q2.enqueue(x);       // Enqueue into q2
        while (!q1.isEmpty()) { // Move all from q1 to q2
            q2.enqueue(q1.dequeue());
        }
        // Swap q1 and q2
        Queue temp = q1;     // Store q1 in temp
        q1 = q2;             // Assign q2 to q1
        q2 = temp;           // Assign temp to q2
    }

    int pop() {              // Pop operation
        if (q1.isEmpty()) {  // If empty
            cout << "Stack is empty\n"; // Print message
            return -1;
        }
        return q1.dequeue(); // Dequeue front of q1 (top)
    }
};

int main() {                 // Main function
    StackUsingQueues s;      // Create stack
    s.push(1);              // Push 1
    s.push(2);              // Push 2
    s.push(3);              // Push 3
    cout << "Popped: " << s.pop() << "\n"; // Pop (3)
    cout << "Popped: " << s.pop() << "\n"; // Pop (2)
    s.push(4);              // Push 40
    cout << "Popped: " << s.pop() << "\n"; // Pop (4)
    cout << "Popped: " << s.pop() << "\n"; // Pop (1)
    return 0;
}
