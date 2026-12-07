
#include <iostream>       // For input and output
#include <queue>           // For using queue
using namespace std;       // To avoid writing std::

const int V = 5;           // Total number of vertices

// BFS function
void BFS(int graph[V][V], int start)
{
    bool visited[V] = {false};  // Initially, all vertices are unvisited

    queue<int> q;               // Create a queue

    visited[start] = true;      // Mark starting vertex as visited

    q.push(start);              // Insert starting vertex into queue

    while (!q.empty())          // Repeat until queue becomes empty
    {
        int vertex = q.front(); // Get front vertex of queue

        q.pop();                // Remove front vertex from queue

        cout << vertex << " ";  // Print the visited vertex

        // Check all adjacent vertices
        for (int i = 0; i < V; i++)
        {
            // Check if edge exists and vertex is not visited
            if (graph[vertex][i] == 1 && !visited[i])
            {
                visited[i] = true;  // Mark vertex as visited

                q.push(i);          // Insert vertex into queue
            }
        }
    }
}

int main()
{
    // Adjacency matrix representation of graph
    int graph[V][V] = {
        {0, 1, 1, 0, 0},
        {1, 0, 0, 1, 0},
        {1, 0, 0, 0, 1},
        {0, 1, 0, 0, 1},
        {0, 0, 1, 1, 0}
    };

    cout << "BFS Traversal: ";

    BFS(graph, 0);           // Start BFS from vertex 0

    return 0;                // End program
}

