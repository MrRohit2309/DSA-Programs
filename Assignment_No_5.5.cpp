#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// BFS Traversal
void BFS(int start, int n, vector<vector<int>>& adj, vector<bool>& visited) {
    queue<int> q;
    visited[start] = true;
    q.push(start);

    cout << "BFS Traversal: ";
    while (!q.empty()) {
        int node = q.front();
        q.pop();
        cout << node << " ";

        for (int v : adj[node]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    cout << endl;
}

// DFS Traversal
void DFS(int node, int n, vector<vector<int>>& adj, vector<bool>& visited) {
    visited[node] = true;
    cout << node << " ";

    for (int v : adj[node]) {
        if (!visited[v])
            DFS(v, n, adj, visited);
    }
}

int main() {
    int n, edges;
    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> edges;

    vector<vector<int>> adj(n);

    cout << "Enter edges (u v) for an undirected graph:\n";
    for (int i = 0; i < edges; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);  // remove for directed graph
    }

    cout << "\nAdjacency List Representation:\n";
    for (int i = 0; i < n; i++) {
        cout << i << " -> ";
        for (int v : adj[i]) cout << v << " ";
        cout << endl;
    }

    int start;
    cout << "\nEnter starting vertex for BFS & DFS: ";
    cin >> start;

    vector<bool> visited(n, false);
    BFS(start, n, adj, visited);

    fill(visited.begin(), visited.end(), false); // reset visited for DFS
    cout << "DFS Traversal: ";
    DFS(start, n, adj, visited);
    cout << endl;

    return 0;
}