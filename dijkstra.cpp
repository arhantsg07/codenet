#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int pick(const vector<int> &dist, const vector<bool> &used)
{
    int m = INT_MAX, idx = -1;
    for (int i = 0; i < (int)dist.size(); i++)
        if (!used[i] && dist[i] <= m)
        {
            m = dist[i];
            idx = i;
        }
    return idx;
}

int main()
{
    int n;
    cout << "Vertices ";
    cin >> n;

    vector<vector<int>> g(n, vector<int>(n));
    cout << "Matrix\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> g[i][j];

    int src;
    cout << "Source ";
    cin >> src;

    vector<int> dist(n, INT_MAX);
    vector<bool> used(n, false);
    dist[src] = 0;

    for (int c = 0; c < n - 1; c++)
    {
        int u = pick(dist, used);
        if (u == -1)
            break;
        used[u] = true;
        for (int v = 0; v < n; v++)
            if (!used[v] && g[u][v] > 0 && dist[u] != INT_MAX && dist[u] + g[u][v] < dist[v])
                dist[v] = dist[u] + g[u][v];
    }

    for (int i = 0; i < n; i++)
        cout << i << " " << (dist[i] == INT_MAX ? -1 : dist[i]) << "\n";
    return 0;
}
