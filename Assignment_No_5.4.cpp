#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

typedef pair<int, int> pii; // (distance, vertex)

// Dijkstra’s Algorithm
void dijkstra(int start, int end, int n, vector<vector<pii>>& adj) {
    vector<int> dist(n, INT_MAX);
    priority_queue<pii, vector<pii>, greater<pii>> pq; // min-heap

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        int currDist = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (u == end) break;  // stop early if we reached destination

        for (auto &edge : adj[u]) {
            int v = edge.first;     // neighbor node
            int weight = edge.second;

            if (currDist + weight < dist[v]) {
                dist[v] = currDist + weight;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[end] == INT_MAX)
        cout << "No path exists from " << start << " to " << end << endl;
    else
        cout << "Shortest Distance from " << start << " to " << end << " = " << dist[end] << endl;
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
        adj[v].push_back({u, w}); // for undirected graph
    }

    int start, end;
    cout << "Enter start node: ";
    cin >> start;
    cout << "Enter end node: ";
    cin >> end;

    dijkstra(start, end, n, adj);

    return 0;
}
