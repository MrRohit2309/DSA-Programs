#include <iostream>
#include <vector>
#include <queue>
using namespace std;

typedef pair<int, int> pii;  // (weight, vertex)

void prims(int n, vector<vector<pii>>& adj, int start) {
    priority_queue<pii, vector<pii>, greater<pii>> pq;  // min-heap
    vector<bool> visited(n, false);
    vector<int> parent(n, -1);  // store MST structure
    vector<int> key(n, 1e9);    // store minimum weight edges

    key[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        for (auto &edge : adj[u]) {
            int v = edge.first;
            int weight = edge.second;

            if (!visited[v] && weight < key[v]) {
                key[v] = weight;
                pq.push({weight, v});
                parent[v] = u;
            }
        }
    }

    cout << "\nMinimum Spanning Tree (Prim's Result):\n";
    int totalCost = 0;
    for (int i = 0; i < n; i++) {
        if (parent[i] != -1) {
            cout << parent[i] << " - " << i << "  Weight: " << key[i] << endl;
            totalCost += key[i];
        }
    }
    cout << "Total Minimum Cost = " << totalCost << endl;
}

int main() {
    int n, edges;
    cout << "Enter number of vertices: ";
    cin >> n;

    vector<vector<pii>> adj(n);

    cout << "Enter number of edges: ";
    cin >> edges;

    cout << "Enter edges in format: u v weight\n";
    for (int i = 0; i < edges; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});  // undirected graph
    }

    int start;
    cout << "Enter starting vertex for Prim’s: ";
    cin >> start;

    prims(n, adj, start);

    return 0;
}