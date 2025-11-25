#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int minIdx(const vector<int>& d, const vector<bool>& s) {
    int m = INT_MAX, idx = -1;
    for (int i = 0; i < (int)d.size(); i++) if (!s[i] && d[i] <= m) { m = d[i]; idx = i; }
    return idx;
}

int main() {
    int n;
    cout << "Nodes ";
    cin >> n;

    vector<vector<int>> g(n, vector<int>(n));
    cout << "Matrix\n";
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) cin >> g[i][j];

    int src;
    cout << "Source ";
    cin >> src;

    vector<int> dist(n, INT_MAX), parent(n, -1);
    vector<bool> done(n, false);
    dist[src] = 0;

    for (int c = 0; c < n - 1; c++) {
        int u = minIdx(dist, done);
        if (u == -1) break;
        done[u] = true;
        for (int v = 0; v < n; v++) if (!done[v] && g[u][v] > 0 && dist[u] != INT_MAX && dist[u] + g[u][v] < dist[v]) { dist[v] = dist[u] + g[u][v]; parent[v] = u; }
    }

    cout << "Node Cost NextHop\n";
    for (int i = 0; i < n; i++) {
        int nh = i;
        while (parent[nh] != -1 && parent[nh] != src) nh = parent[nh];
        if (parent[nh] == -1) nh = i;
        cout << i << " " << (dist[i] == INT_MAX ? -1 : dist[i]) << " " << (i == src ? src : nh) << "\n";
    }
    return 0;
}
