#include <iostream>          // Include iostream
using namespace std;         // Standard namespace

class Node {                 // Node class
public:
    int data;                // Data
    Node* next;              // Next
    Node(int v) { data = v; next = nullptr; } // Constructor
};

class Queue {                // Linked queue
private:
    Node* front;             // Front
    Node* rear;              // Rear
public:
    Queue() { front = rear = nullptr; } // Constructor

    bool isEmpty() { return front == nullptr; } // Empty

    void enqueue(int x) {    // Enqueue
        Node* n = new Node(x); // Create
        if (rear == nullptr) { front = rear = n; return; } // Empty case
        rear->next = n; rear = n; // Link and update
    }

    int dequeue() {          // Dequeue
        if (isEmpty()) return -1; // Empty
        int v = front->data;  // Get data
        Node* t = front;      // Store
        front = front->next;  // Move
        if (front == nullptr) rear = nullptr; // Reset
        delete t;             // Free
        return v;             // Return
    }
};

void selectionSortUsingQueues(int input[], int n) { // Selection sort using linked queue
    Queue q;                 // Main queue
    for (int i = 0; i < n; i++) q.enqueue(input[i]); // Enqueue all

    for (int i = 0; i < n - 1; i++) { // Pass loop
        int minVal = q.dequeue(); // Assume min
        Queue temp;          // Temp queue
        for (int j = i + 1; j < n; j++) { // Scan remaining
            int v = q.dequeue(); // Get next
            if (v < minVal) { temp.enqueue(minVal); minVal = v; } // New min
            else temp.enqueue(v); // Keep
        }
        input[i] = minVal;   // Place min
        while (!temp.isEmpty()) q.enqueue(temp.dequeue()); // Restore
    }
    input[n - 1] = q.dequeue(); // Last element
}

int main() {                 // Main
    int arr[] = {64, 25, 12, 22, 11}; // Sample
    int n = sizeof(arr) / sizeof(arr[0]); // Size
    selectionSortUsingQueues(arr, n); // Sort
    cout << "Sorted array: "; // Print
    for (int i = 0; i < n; i++) cout << arr[i] << " "; // Each
    cout << "\n";            // Newline
    return 0;
}
