#include <iostream>          // Include iostream
using namespace std;         // Standard namespace

#define MAX 100              // Maximum size

class Queue {                // Array-based queue
private:
    int arr[MAX];            // Array storage
    int front, rear;         // Front and rear indices
public:
    Queue() { front = 0; rear = -1; } // Constructor

    bool isEmpty() { return front > rear; } // Empty check

    void enqueue(int x) {    // Enqueue
        if (rear == MAX - 1) return; // Silent fail if full
        arr[++rear] = x;     // Insert element
    }

    int dequeue() {          // Dequeue
        if (isEmpty()) return -1; // Return -1 if empty
        return arr[front++]; // Return front and increment
    }

    int size() { return rear - front + 1; } // Size
};

void bubbleSortUsingQueues(int input[], int n) { // Bubble sort using queue
    Queue q;                 // Create queue
    for (int i = 0; i < n; i++) { // Loop to enqueue all elements
        q.enqueue(input[i]); // Enqueue each element
    }

    for (int i = 0; i < n - 1; i++) { // Outer pass loop
        int sz = q.size();   // Current queue size
        bool swapped = false; // Flag for early exit
        for (int j = 0; j < sz - 1; j++) { // Inner loop to compare pairs
            int a = q.dequeue(); // Dequeue first element
            int b = q.dequeue(); // Dequeue second element
            if (a > b) {     // If out of order
                q.enqueue(b); // Enqueue smaller first
                q.enqueue(a); // Enqueue larger second
                swapped = true; // Mark swapped
            } else {
                q.enqueue(a); // Enqueue in original order
                q.enqueue(b); // Enqueue b
            }
        }
        q.enqueue(q.dequeue()); // Move last element (from previous pass) to rear
        if (!swapped) break; // Early exit if no swaps
    }

    for (int i = 0; i < n; i++) { // Extract sorted elements
        input[i] = q.dequeue(); // Dequeue into array
    }
}

int main() {                 // Main function
    int arr[] = {5, 1, 4, 2, 8}; // Sample array
    int n = sizeof(arr) / sizeof(arr[0]); // Size
    bubbleSortUsingQueues(arr, n); // Sort
    cout << "Sorted array: "; // Print message
    for (int i = 0; i < n; i++) cout << arr[i] << " "; // Print each
    cout << "\n";            // Newline
    return 0;
}
