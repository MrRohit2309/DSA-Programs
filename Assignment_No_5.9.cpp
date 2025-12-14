#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Structure for Edge
struct Edge {
    int u, v, w;
};

// Disjoint Set Union (Union-Find)
class DSU {
public:
    vector<int> parent, rank;

    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]); // path compression
        return parent[x];
    }

    void unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx != ry) {
            if (rank[rx] < rank[ry]) parent[rx] = ry;
            else if (rank[ry] < rank[rx]) parent[ry] = rx;
            else {
                parent[ry] = rx;
                rank[rx]++;
            }
        }
    }
};

// Sorting edges by weight
bool compare(Edge a, Edge b) {
    return a.w < b.w;
}

int main() {
    int n, edgesCount;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> edgesCount;

    vector<vector<pair<int,int>>> adj(n); // adjacency list
    vector<Edge> edges(edgesCount);

    cout << "Enter edges (u v weight):\n";
    for (int i = 0; i < edgesCount; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;

        adj[edges[i].u].push_back({edges[i].v, edges[i].w});
        adj[edges[i].v].push_back({edges[i].u, edges[i].w});  // undirected graph
    }

    // Sort edges by weight
    sort(edges.begin(), edges.end(), compare);

    DSU dsu(n);
    vector<Edge> mst;
    int totalCost = 0;

    cout << "\nApplying Kruskal's Algorithm...\n";

    // Processing edges
    for (auto &e : edges) {
        int pu = dsu.find(e.u);
        int pv = dsu.find(e.v);

        if (pu != pv) {     // no cycle
            mst.push_back(e);
            totalCost += e.w;
            dsu.unite(pu, pv);
        }
    }

    // Output MST
    cout << "\nMinimum Spanning Tree (Kruskal's Result):\n";
    for (auto &e : mst) {
        cout << e.u << " -- " << e.v << "  Weight: " << e.w << endl;
    }

    cout << "Total Minimum Cost = " << totalCost << endl;

    return 0;
}