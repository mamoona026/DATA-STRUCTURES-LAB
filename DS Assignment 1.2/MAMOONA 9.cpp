#include <iostream>          // Include iostream
using namespace std;         // Standard namespace

#define MAX 100              // Max size

class Stack {                // Array-based stack
private:
    int arr[MAX];            // Storage
    int top;                 // Top index
public:
    Stack() { top = -1; }    // Constructor

    bool isEmpty() { return top == -1; } // Empty
    bool isFull() { return top == MAX - 1; } // Full

    void push(int x) { if (!isFull()) arr[++top] = x; } // Push

    int pop() { if (isEmpty()) return -1; return arr[top--]; } // Pop

    int peek() { if (isEmpty()) return -1; return arr[top]; } // Peek
};

void insertionSortUsingStacks(int input[], int n) { // Insertion sort using stacks
    Stack s1, s2;            // s1: sorted stack, s2: temp stack

    for (int i = 0; i < n; i++) { // Process each element
        int current = input[i]; // Current element to insert

        // Move elements greater than current from s1 to s2
        while (!s1.isEmpty() && s1.peek() > current) { // While top > current
            s2.push(s1.pop()); // Move to s2
        }
        s1.push(current);    // Push current into correct position

        while (!s2.isEmpty()) { // Restore elements from s2
            s1.push(s2.pop()); // Push back to s1
        }
    }

    // s1 has elements in sorted order (top = largest), extract in reverse
    for (int i = n - 1; i >= 0; i--) { // Fill array from end
        input[i] = s1.pop(); // Pop elements (largest first)
    }
}

int main() {                 // Main
    int arr[] = {12, 11, 13, 5, 6}; // Sample
    int n = sizeof(arr) / sizeof(arr[0]); // Size
    insertionSortUsingStacks(arr, n); // Sort
    cout << "Sorted array: "; // Print
    for (int i = 0; i < n; i++) cout << arr[i] << " "; // Each
    cout << "\n";            // Newline
    return 0;
}
