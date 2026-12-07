#include <iostream>          // Include iostream
using namespace std;         // Use standard namespace

class Node {                 // Node class for linked list
public:
    int data;                // Data value
    Node* next;              // Pointer to next node
    Node(int val) {          // Constructor
        data = val;          // Set data
        next = nullptr;      // Set next to null
    }
};

class Stack {                // Linked-list based stack
private:
    Node* top;               // Pointer to top node
public:
    Stack() {                // Constructor
        top = nullptr;       // Initialize top as null
    }

    bool isEmpty() {         // Check if empty
        return top == nullptr; // True if top is null
    }

    void push(int x) {       // Push operation
        Node* newNode = new Node(x); // Create new node
        newNode->next = top; // Point new node's next to current top
        top = newNode;       // Update top to new node
    }

    int pop() {              // Pop operation
        if (isEmpty()) {     // If empty
            cout << "Stack Underflow\n"; // Print message
            return -1;       // Return -1
        }
        int val = top->data; // Store top data
        Node* temp = top;    // Store temp pointer
        top = top->next;     // Move top to next node
        delete temp;         // Delete old top node
        return val;          // Return popped value
    }
};

class QueueUsingStacks {     // Queue using two linked stacks
private:
    Stack s1, s2;            // Two stacks
public:
    void enqueue(int x) {    // Enqueue
        s1.push(x);          // Push to s1
    }

    int dequeue() {          // Dequeue
        if (s1.isEmpty() && s2.isEmpty()) { // If both empty
            cout << "Queue is empty\n"; // Print message
            return -1;
        }
        if (s2.isEmpty()) {  // If s2 empty
            while (!s1.isEmpty()) { // Move all from s1 to s2
                s2.push(s1.pop());
            }
        }
        return s2.pop();     // Pop from s2
    }
};

int main() {                 // Main function
    QueueUsingStacks q;      // Create queue
    q.enqueue(10);            // Enqueue 1
    q.enqueue(20);            // Enqueue 2
    q.enqueue(30);            // Enqueue 3
    cout << "Dequeued: " << q.dequeue() << "\n"; // Dequeue (10)
    cout << "Dequeued: " << q.dequeue() << "\n"; // Dequeue (20)
    q.enqueue(40);            // Enqueue 4
    cout << "Dequeued: " << q.dequeue() << "\n"; // Dequeue (30)
    cout << "Dequeued: " << q.dequeue() << "\n"; // Dequeue (40)
    return 0;                // Exit
}
