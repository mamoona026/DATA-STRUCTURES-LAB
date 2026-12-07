#include <iostream>          // Include iostream
using namespace std;         // Standard namespace

class Node {                 // Node for linked stack
public:
    int data;                // Data
    Node* next;              // Next
    Node(int v) { data = v; next = nullptr; } // Constructor
};

class Stack {                // Linked-list stack
private:
    Node* top;               // Top node
public:
    Stack() { top = nullptr; } // Constructor

    bool isEmpty() { return top == nullptr; } // Empty

    void push(int x) {       // Push
        Node* n = new Node(x); // Create node
        n->next = top;       // Link to top
        top = n;             // Update top
    }

    int pop() {              // Pop
        if (isEmpty()) return -1; // Empty
        int v = top->data;   // Get data
        Node* t = top;       // Store
        top = top->next;     // Move top
        delete t;            // Free
        return v;            // Return
    }

    int peek() {             // Peek
        if (isEmpty()) return -1; // Empty
        return top->data;    // Return data
    }
};

void insertionSortUsingStacks(int input[], int n) { // Insertion sort using linked stacks
    Stack s1, s2;            // s1 sorted, s2 temp

    for (int i = 0; i < n; i++) { // Process each
        int current = input[i]; // Current element

        while (!s1.isEmpty() && s1.peek() > current) { // Find position
            s2.push(s1.pop()); // Move larger to s2
        }
        s1.push(current);    // Push current
        while (!s2.isEmpty()) { // Restore
            s1.push(s2.pop()); // Push back
        }
    }

    for (int i = n - 1; i >= 0; i--) { // Fill array from end
        input[i] = s1.pop(); // Pop largest first
    }
}

int main() {                 // Main
    int arr[] = {9, 3, 7, 1, 5}; // Sample
    int n = sizeof(arr) / sizeof(arr[0]); // Size
    insertionSortUsingStacks(arr, n); // Sort
    cout << "Sorted array: "; // Print
    for (int i = 0; i < n; i++) cout << arr[i] << " "; // Each
    cout << "\n";            // Newline
    return 0;
}
