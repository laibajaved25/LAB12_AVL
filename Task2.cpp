#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph {
    int vertices;
    vector<vector<int>> adj;

public:
    Graph(int v) {
        vertices = v;
        adj.resize(v);
    }

    // Adds an edge between two vertices
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Displays the adjacency list
    void display() {
        cout << "\nAdjacency List:\n";

        for (int i = 0; i < vertices; i++) {
            cout << i << " -> ";

            for (int j : adj[i])
                cout << j << " ";

            cout << endl;
        }
    }

    // Performs BFS traversal
    void BFS(int start) {
        vector<bool> visited(vertices, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "BFS Traversal: ";

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            cout << node << " ";

            for (int neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }

        cout << endl;
    }

    // Performs DFS traversal
    void DFS(int node, vector<bool>& visited) {
        visited[node] = true;
        cout << node << " ";

        for (int neighbor : adj[node]) {
            if (!visited[neighbor])
                DFS(neighbor, visited);
        }
    }

    // Checks for a cycle using DFS
    bool isCyclic(int node, int parent, vector<bool>& visited) {
        visited[node] = true;

        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                if (isCyclic(neighbor, node, visited))
                    return true;
            }
            else if (neighbor != parent) {
                return true;
            }
        }

        return false;
    }

    void checkCycle() {
        vector<bool> visited(vertices, false);

        for (int i = 0; i < vertices; i++) {
            if (!visited[i]) {
                if (isCyclic(i, -1, visited)) {
                    cout << "\nCycle Detected in Graph\n";
                    return;
                }
            }
        }

        cout << "\nNo Cycle Found in Graph\n";
    }

    void performDFS(int start) {
        vector<bool> visited(vertices, false);

        cout << "DFS Traversal: ";
        DFS(start, visited);
        cout << endl;
    }
};

int main() {
    int n, e, u, v, start;

    cout << "Enter number of vertices: ";
    cin >> n;

    Graph g(n);

    cout << "Enter number of edges: ";
    cin >> e;

    cout << "Enter edges (u v):\n";

    for (int i = 0; i < e; i++) {
        cin >> u >> v;
        g.addEdge(u, v);
    }

    g.display();

    cout << "\nEnter starting vertex: ";
    cin >> start;

    if (start < 0 || start >= n) {
        cout << "Invalid starting vertex\n";
        return 0;
    }

    g.BFS(start);
    g.performDFS(start);
    g.checkCycle();

    return 0;
}
