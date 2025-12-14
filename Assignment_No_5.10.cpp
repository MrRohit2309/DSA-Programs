#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

typedef pair<int, int> pii; // (distance, vertex)

// Dijkstra Algorithm Function
void dijkstra(int start, int end, int n, vector<vector<pii>>& adj) {
    vector<int> dist(n, INT_MAX);         // store shortest distances
    vector<bool> visited(n, false);       // visited array

    priority_queue<pii, vector<pii>, greater<pii>> pq;  // min-heap

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        for (auto &edge : adj[u]) {
            int v = edge.first;      // next node
            int w = edge.second;     // weight

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[end] == INT_MAX)
        cout << "\nNo path exists from " << start << " to " << end << endl;
    else
        cout << "\nShortest Distance from " << start << " to " << end << " = " << dist[end] << endl;
}

int main() {
    int n, edges;
    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> edges;

    vector<vector<pii>> adj(n);  // adjacency list

    cout << "Enter edges as (u v weight):\n";
    for (int i = 0; i < edges; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});  // Undirected Graph
    }

    int start, end;
    cout << "\nEnter starting vertex: ";
    cin >> start;
    cout << "Enter ending vertex: ";
    cin >> end;

    dijkstra(start, end, n, adj);

    return 0;
}