#include <iostream>
#include <vector>
#include <climits>
using namespace std;
int pick(const vector<int> &d, const vector<bool> &used)
{
    int m = INT_MAX, idx = -1;
    for (int i = 0; i < (int)d.size(); i++)
        if (!used[i] && d[i] <= m)
        {
            m = d[i];
            idx = i;
        }
    return idx;
}
int main()
{
    int n;
    cout << "Vertices: ";
    cin >> n;
    vector<vector<int>> g(n, vector<int>(n));
    cout << "Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> g[i][j];
    int src, dst;
    cout << "Source: ";
    cin >> src;
    cout << "Dest: ";
    cin >> dst;
    vector<int> dist(n, INT_MAX), parent(n, -1);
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
            {
                dist[v] = dist[u] + g[u][v];
                parent[v] = u;
            }
    }
    if (dist[dst] == INT_MAX)
    {
        cout << "No path" << endl;
        return 0;
    }
    cout << "Cost " << dist[dst] << endl;
    vector<int> path;
    for (int v = dst; v != -1; v = parent[v])
        path.push_back(v);
    cout << "Path ";
    for (int i = path.size() - 1; i >= 0; i--)
    {
        cout << path[i];
        if (i)
            cout << "->";
    }
    cout << endl;
    return 0;
}
