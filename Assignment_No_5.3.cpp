#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;   // source, destination, weight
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
            parent[x] = find(parent[x]); 
        return parent[x];
    }

    void unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx != ry) {
            if (rank[rx] < rank[ry]) parent[rx] = ry;
            else if (rank[ry] < rank[rx]) parent[ry] = rx;
            else { parent[ry] = rx; rank[rx]++; }
        }
    }
};

bool cmp(Edge a, Edge b) {
    return a.w < b.w;  // sort edges by weight
}

int main() {
    int n, edgesCount;
    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> edgesCount;

    vector<Edge> edges(edgesCount);

    cout << "Enter edges (u v weight):\n";
    for (int i = 0; i < edgesCount; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    // Sort edges by weight
    sort(edges.begin(), edges.end(), cmp);

    DSU dsu(n);
    vector<Edge> mst;
    int totalCost = 0;

    cout << "\nApplying Kruskal's Algorithm...\n";

    for (auto &e : edges) {
        if (dsu.find(e.u) != dsu.find(e.v)) { // if not forming cycle
            mst.push_back(e);
            totalCost += e.w;
            dsu.unite(e.u, e.v);
        }
    }

    // Print MST
    cout << "\nMinimum Spanning Tree (Kruskal’s Result):\n";
    for (auto &e : mst) {
        cout << e.u << " - " << e.v << "  Weight: " << e.w << endl;
    }
    cout << "Total Minimum Cost = " << totalCost << endl;

    return 0;
}