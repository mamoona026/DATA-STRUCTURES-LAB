#include <iostream>          // Include iostream for input/output operations
using namespace std;         // Use standard namespace

#define MAX 100              // Define maximum size for the array-based stacks

class Stack {                // Create a Stack class using arrays
private:                     // Private members
    int arr[MAX];            // Array to store stack elements
    int top;                 // Variable to track the top index
public:                      // Public members
    Stack() {                // Constructor
        top = -1;            // Initialize top to -1 (empty stack)
    }

    bool isEmpty() {         // Check if stack is empty
        return top == -1;    // Return true if top is -1
    }

    bool isFull() {          // Check if stack is full
        return top == MAX - 1; // Return true if top reached MAX-1
    }

    void push(int x) {       // Push an element onto the stack
        if (isFull()) {      // If stack is full
            cout << "Stack Overflow\n"; // Print overflow message
            return;          // Exit the function
        }
        arr[++top] = x;      // Increment top and store element
    }

    int pop() {              // Pop an element from the stack
        if (isEmpty()) {     // If stack is empty
            cout << "Stack Underflow\n"; // Print underflow message
            return -1;       // Return -1 as error
        }
        return arr[top--];   // Return top element and decrement top
    }

    int peek() {             // Peek top element
        if (isEmpty()) return -1; // Return -1 if empty
        return arr[top];     // Return element at top
    }
};

class QueueUsingStacks {     // Queue implemented using two stacks
private:
    Stack s1, s2;            // Two stack objects (enqueue stack and dequeue stack)
public:
    void enqueue(int x) {    // Enqueue operation
        s1.push(x);          // Push new element onto s1
    }

    int dequeue() {          // Dequeue operation
        if (s1.isEmpty() && s2.isEmpty()) { // If both stacks empty
            cout << "Queue is empty\n"; // Print empty message
            return -1;       // Return -1
        }
        if (s2.isEmpty()) {  // If s2 is empty, transfer all from s1
            while (!s1.isEmpty()) { // Loop while s1 not empty
                s2.push(s1.pop()); // Move element from s1 to s2
            }
        }
        return s2.pop();     // Pop from s2 (front of queue)
    }

    bool isEmpty() {         // Check if queue empty
        return s1.isEmpty() && s2.isEmpty(); // True if both stacks empty
    }
};

int main() {                 // Main function
    QueueUsingStacks q;      // Create queue object
    q.enqueue(10);           // Enqueue 10
    q.enqueue(20);           // Enqueue 20
    q.enqueue(30);           // Enqueue 30
    cout << "Dequeued: " << q.dequeue() << "\n"; // Dequeue and print (10)
    cout << "Dequeued: " << q.dequeue() << "\n"; // Dequeue and print (20)
    q.enqueue(40);           // Enqueue 40
    cout << "Dequeued: " << q.dequeue() << "\n"; // Dequeue and print (30)
    cout << "Dequeued: " << q.dequeue() << "\n"; // Dequeue and print (40)
    return 0;                // Exit program
}
