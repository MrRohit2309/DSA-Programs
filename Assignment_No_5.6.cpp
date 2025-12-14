#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Structure to represent an edge
struct Edge {
    int u, v, w;
};

// Find parent for Disjoint Set
int findParent(int v, vector<int>& parent) {
    if (parent[v] == v)
        return v;
    return parent[v] = findParent(parent[v], parent);
}

// Union function
void unionSets(int a, int b, vector<int>& parent, vector<int>& rank) {
    a = findParent(a, parent);
    b = findParent(b, parent);

    if (a != b) {
        if (rank[a] < rank[b])
            parent[a] = b;
        else if (rank[a] > rank[b])
            parent[b] = a;
        else {
            parent[b] = a;
            rank[a]++;
        }
    }
}

int main() {
    int n;
    cout << "Enter number of vertices: ";
    cin >> n;

    int adj[20][20];
    cout << "Enter adjacency matrix (0 if no edge):\n";

    vector<Edge> edges;

    // Matrix input & create edge list
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> adj[i][j];
            if (adj[i][j] != 0 && i < j) {
                edges.push_back({i, j, adj[i][j]});
            }
        }
    }

    // Sort edges by weight
    sort(edges.begin(), edges.end(),
         [](Edge a, Edge b) { return a.w < b.w; });

    vector<int> parent(n), rank(n, 0);

    for (int i = 0; i < n; i++)
        parent[i] = i;

    vector<Edge> mst;
    int totalCost = 0;

    cout << "\nApplying Kruskal’s Algorithm...\n";

    // Kruskal main logic
    for (auto &edge : edges) {
        int pu = findParent(edge.u, parent);
        int pv = findParent(edge.v, parent);

        if (pu != pv) {
            mst.push_back(edge);
            totalCost += edge.w;
            unionSets(pu, pv, parent, rank);
        }
    }

    // Print Minimum Spanning Tree
    cout << "\nMinimum Spanning Tree (edges):\n";
    for (auto &e : mst) {
        cout << e.u << " -- " << e.v << "  Weight: " << e.w << endl;
    }

    cout << "Total Minimum Cost = " << totalCost << endl;

    return 0;
}