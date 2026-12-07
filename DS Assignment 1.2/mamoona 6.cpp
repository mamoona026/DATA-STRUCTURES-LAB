#include <iostream>          // Include iostream
using namespace std;         // Standard namespace

class Node {                 // Node class
public:
    int data;                // Data
    Node* next;              // Next pointer
    Node(int v) { data = v; next = nullptr; } // Constructor
};

class Queue {                // Linked-list queue
private:
    Node* front;             // Front pointer
    Node* rear;              // Rear pointer
public:
    Queue() { front = rear = nullptr; } // Constructor

    bool isEmpty() { return front == nullptr; } // Empty check

    void enqueue(int x) {    // Enqueue
        Node* newNode = new Node(x); // Create node
        if (rear == nullptr) { front = rear = newNode; return; } // If empty
        rear->next = newNode; // Link rear
        rear = newNode;       // Update rear
    }

    int dequeue() {          // Dequeue
        if (isEmpty()) return -1; // Empty check
        int v = front->data;  // Get data
        Node* temp = front;   // Store pointer
        front = front->next;  // Move front
        if (front == nullptr) rear = nullptr; // Reset rear if empty
        delete temp;          // Free memory
        return v;             // Return value
    }
};

void bubbleSortUsingQueues(int input[], int n) { // Bubble sort using linked queue
    Queue q;                 // Create queue
    for (int i = 0; i < n; i++) q.enqueue(input[i]); // Enqueue all

    for (int i = 0; i < n - 1; i++) { // Pass loop
        bool swapped = false; // Swap flag
        int size = n;        // Size to iterate
        for (int j = 0; j < size - 1; j++) { // Inner loop
            int a = q.dequeue(); // First
            int b = q.dequeue(); // Second
            if (a > b) { q.enqueue(b); q.enqueue(a); swapped = true; } // Swap
            else { q.enqueue(a); q.enqueue(b); } // Keep order
        }
        q.enqueue(q.dequeue()); // Rotate last
        if (!swapped) break; // Early exit
    }

    for (int i = 0; i < n; i++) input[i] = q.dequeue(); // Dequeue back
}

int main() {                 // Main
    int arr[] = {5, 1, 4, 2, 8}; // Sample
    int n = sizeof(arr) / sizeof(arr[0]); // Size
    bubbleSortUsingQueues(arr, n); // Sort
    cout << "Sorted array: "; // Print
    for (int i = 0; i < n; i++) cout << arr[i] << " "; // Each
    cout << "\n";            // Newline
    return 0;
}
