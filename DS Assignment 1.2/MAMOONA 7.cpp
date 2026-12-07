#include <iostream>          // Include iostream
using namespace std;         // Standard namespace

#define MAX 100              // Max size

class Queue {                // Array-based queue
private:
    int arr[MAX];            // Storage
    int front, rear;         // Indices
public:
    Queue() { front = 0; rear = -1; } // Constructor

    bool isEmpty() { return front > rear; } // Empty check

    void enqueue(int x) { if (rear < MAX - 1) arr[++rear] = x; } // Enqueue

    int dequeue() { if (isEmpty()) return -1; return arr[front++]; } // Dequeue

    int size() { return rear - front + 1; } // Size
};

void selectionSortUsingQueues(int input[], int n) { // Selection sort using queue
    Queue q;                 // Create queue
    for (int i = 0; i < n; i++) q.enqueue(input[i]); // Enqueue all

    for (int i = 0; i < n - 1; i++) { // Outer loop for position
        int minVal = q.dequeue(); // Assume first is min
        int currentSize = n - i - 1; // Remaining elements count
        Queue temp;          // Temporary queue for others
        for (int j = 0; j < currentSize; j++) { // Scan remaining
            int val = q.dequeue(); // Get element
            if (val < minVal) { // If new min found
                temp.enqueue(minVal); // Push old min to temp
                minVal = val; // Update min
            } else {
                temp.enqueue(val); // Otherwise push val to temp
            }
        }
        input[i] = minVal;   // Place min at correct position
        while (!temp.isEmpty()) { // Restore remaining elements
            q.enqueue(temp.dequeue()); // Enqueue back to q
        }
    }
    input[n - 1] = q.dequeue(); // Last remaining element
}

int main() {                 // Main
    int arr[] = {29, 10, 14, 37, 13}; // Sample
    int n = sizeof(arr) / sizeof(arr[0]); // Size
    selectionSortUsingQueues(arr, n); // Sort
    cout << "Sorted array: "; // Print
    for (int i = 0; i < n; i++) cout << arr[i] << " "; // Each
    cout << "\n";            // Newline
    return 0;
}
