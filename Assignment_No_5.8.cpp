#include <iostream>
#include <vector>
#include <queue>
using namespace std;

typedef pair<int, int> pii;  // (weight, vertex)

// Prim’s Algorithm
void prims(int n, vector<vector<pii>>& adj, int start) {
    priority_queue<pii, vector<pii>, greater<pii>> pq;  // min-heap
    vector<bool> inMST(n, false);
    vector<int> parent(n, -1);
    vector<int> key(n, 1e9);

    key[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();
        inMST[u] = true;

        for (auto &edge : adj[u]) {
            int v = edge.first;
            int wt = edge.second;

            if (!inMST[v] && wt < key[v]) {
                parent[v] = u;
                key[v] = wt;
                pq.push({key[v], v});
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

    cout << "Enter number of edges: ";
    cin >> edges;

    vector<vector<pii>> adj(n);

    cout << "Enter edges in format: u v weight\n";
    for (int i = 0; i < edges; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});  // because graph is undirected
    }

    int start;
    cout << "Enter starting vertex for Prim's algorithm: ";
    cin >> start;

    prims(n, adj, start);

    return 0;
}