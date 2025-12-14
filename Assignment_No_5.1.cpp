#include <iostream>
#include <queue>
using namespace std;

void BFS(int start, int n, int adj[][10], bool visited[]) {
    queue<int> q;
    visited[start] = true;
    q.push(start);

    cout << "BFS Traversal: ";
    while (!q.empty()) {
        int node = q.front();
        q.pop();
        cout << node << " ";

        for (int i = 0; i < n; i++) {
            if (adj[node][i] == 1 && !visited[i]) {
                visited[i] = true;
                q.push(i);
            }
        }
    }
    cout << endl;
}

void DFS(int node, int n, int adj[][10], bool visited[]) {
    visited[node] = true;
    cout << node << " ";

    for (int i = 0; i < n; i++) {
        if (adj[node][i] == 1 && !visited[i]) {
            DFS(i, n, adj, visited);
        }
    }
}

int main() {
    int n;
    cout << "Enter number of vertices: ";
    cin >> n;

    int adj[10][10];
    cout << "Enter adjacency matrix (" << n << "x" << n << "):\n";
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> adj[i][j];
        }
    }

    cout << "\nAdjacency Matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << adj[i][j] << " ";
        }
        cout << endl;
    }

    bool visited[10] = {false};
    int start;
    cout << "\nEnter starting vertex for BFS & DFS: ";
    cin >> start;

    // BFS
    BFS(start, n, adj, visited);

    // Reset visited array
    for (int i = 0; i < n; i++) visited[i] = false;

    // DFS
    cout << "DFS Traversal: ";
    DFS(start, n, adj, visited);
    cout << endl;

    return 0;
}
