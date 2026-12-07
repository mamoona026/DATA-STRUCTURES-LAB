
#include <iostream>       // For input and output
#include <vector>         // For using vector
using namespace std;      // To avoid writing std::

const int V = 5;          // Total number of vertices

// Recursive DFS function
void DFS(int graph[V][V], int vertex, bool visited[V])
{
    visited[vertex] = true;       // Mark current vertex as visited

    cout << vertex << " ";        // Print current vertex

    // Visit all adjacent vertices
    for (int i = 0; i < V; i++)
    {
        // Check if edge exists and vertex is not visited
        if (graph[vertex][i] == 1 && !visited[i])
        {
            DFS(graph, i, visited);  // Recursive call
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

    bool visited[V] = {false};   // Initially, all vertices are unvisited

    cout << "DFS Traversal: ";

    DFS(graph, 0, visited);      // Start DFS from vertex 0

    return 0;                    // End program
}

