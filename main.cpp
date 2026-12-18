// DSA Task 4: Breadth-First Search (BFS) and Depth-First Search (DFS)
// Graph is stored as an adjacency list and is undirected.

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
using namespace std;

class Graph {
private:
    int V;                        // number of vertices (0 .. V-1)
    vector<vector<int>> adj;      // adjacency list

    // Recursive helper for DFS
    void dfsHelper(int u, vector<bool>& visited) {
        visited[u] = true;
        cout << u << " ";
        for (int v : adj[u]) {
            if (!visited[v]) {
                dfsHelper(v, visited);
            }
        }
    }

public:
    Graph(int vertices) : V(vertices), adj(vertices) {}

    // Add an undirected edge between u and v
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void printGraph() const {
        cout << "Adjacency list:\n";
        for (int i = 0; i < V; i++) {
            cout << "  " << i << " -> ";
            for (int v : adj[i]) cout << v << " ";
            cout << "\n";
        }
    }

    // ---------- BFS: uses a QUEUE (first in, first out) ----------
    void bfs(int start) {
        vector<bool> visited(V, false);
        queue<int> q;

        visited[start] = true;      // mark when we enqueue, so no vertex is queued twice
        q.push(start);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cout << u << " ";

            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
        cout << "\n";
    }

    // ---------- DFS (recursive): uses the call stack ----------
    void dfs(int start) {
        vector<bool> visited(V, false);
        dfsHelper(start, visited);
        cout << "\n";
    }

    // ---------- DFS (iterative): uses an explicit STACK (last in, first out) ----------
    void dfsIterative(int start) {
        vector<bool> visited(V, false);
        stack<int> s;

        s.push(start);

        while (!s.empty()) {
            int u = s.top();
            s.pop();

            if (visited[u]) continue;
            visited[u] = true;
            cout << u << " ";

            // Push neighbours in reverse so the first neighbour is visited first
            for (int i = (int)adj[u].size() - 1; i >= 0; i--) {
                if (!visited[adj[u][i]]) {
                    s.push(adj[u][i]);
                }
            }
        }
        cout << "\n";
    }

    int size() const { return V; }
};

// Run BFS and DFS from a start vertex and print the results
void runTraversals(Graph& g, int start) {
    g.printGraph();
    cout << "\nBFS from " << start << ": ";
    g.bfs(start);
    cout << "DFS (recursive) from " << start << ": ";
    g.dfs(start);
    cout << "DFS (iterative) from " << start << ": ";
    g.dfsIterative(start);
}

int main() {
    cout << "=== BFS and DFS Demo ===\n";
    cout << "1. Use sample graph\n";
    cout << "2. Enter my own graph\n";
    cout << "Choice: ";

    int choice;
    cin >> choice;

    if (choice == 2) {
        int n, m;
        cout << "Number of vertices (numbered 0 to n-1): ";
        cin >> n;
        cout << "Number of edges: ";
        cin >> m;

        if (n <= 0 || m < 0) {
            cout << "Invalid input.\n";
            return 1;
        }

        Graph g(n);
        cout << "Enter each edge as two vertices (e.g. 0 1):\n";
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            if (u < 0 || u >= n || v < 0 || v >= n) {
                cout << "Vertex out of range, try again.\n";
                i--;
                continue;
            }
            g.addEdge(u, v);
        }

        int start;
        cout << "Start vertex: ";
        cin >> start;
        if (start < 0 || start >= n) {
            cout << "Invalid start vertex.\n";
            return 1;
        }

        cout << "\n";
        runTraversals(g, start);
    } else {
        // Sample graph (7 vertices, 7 edges):
        // 0-1, 0-2, 1-3, 1-4, 2-5, 4-5, 5-6
        Graph g(7);
        g.addEdge(0, 1);
        g.addEdge(0, 2);
        g.addEdge(1, 3);
        g.addEdge(1, 4);
        g.addEdge(2, 5);
        g.addEdge(4, 5);
        g.addEdge(5, 6);

        cout << "\n";
        runTraversals(g, 0);
    }

    return 0;
}