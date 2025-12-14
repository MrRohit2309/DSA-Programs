#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int minDistance(vector<int>& dist, vector<bool>& visited, int n) {
    int minVal = INT_MAX, minIndex = -1;

    for (int i = 0; i < n; i++) {
        if (!visited[i] && dist[i] < minVal) {
            minVal = dist[i];
            minIndex = i;
        }
    }
    return minIndex;
}

void dijkstra(int start, int end, int n, vector<vector<int>>& graph) {
    vector<int> dist(n, INT_MAX);
    vector<bool> visited(n, false);

    dist[start] = 0;

    for (int count = 0; count < n - 1; count++) {
        int u = minDistance(dist, visited, n);
        visited[u] = true;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && graph[u][v] != 0 &&
                dist[u] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    if (dist[end] == INT_MAX)
        cout << "\nNo path exists from " << start << " to " << end << endl;
    else
        cout << "\nShortest Distance from " << start << " to " << end << " = " << dist[end] << endl;
}

int main() {
    int n;
    cout << "Enter number of vertices: ";
    cin >> n;

    vector<vector<int>> graph(n, vector<int>(n));

    cout << "Enter adjacency matrix (" << n << "x" << n << "), 0 for no edge:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> graph[i][j];
        }
    }

    cout << "\nAdjacency Matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << graph[i][j] << " ";
        }
        cout << endl;
    }

    int start, end;
    cout << "\nEnter start vertex: ";
    cin >> start;
    cout << "Enter end vertex: ";
    cin >> end;

    dijkstra(start, end, n, graph);

    return 0;
}