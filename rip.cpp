#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cout << "Nodes ";
    cin >> n;

    vector<vector<int>> cost(n, vector<int>(n));
    cout << "Matrix\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> cost[i][j];
            if (i == j) cost[i][j] = 0;
        }
    }

    vector<vector<int>> dist(n, vector<int>(n));
    vector<vector<int>> via(n, vector<int>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dist[i][j] = cost[i][j];
            via[i][j] = j;
        }
    }

    bool changed;
    do {
        changed = false;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                for (int k = 0; k < n; k++) {
                    if (dist[i][k] < 16 && dist[k][j] < 16) {
                        int nd = dist[i][k] + dist[k][j];
                        if (nd < dist[i][j] && nd < 16) {
                            dist[i][j] = nd;
                            via[i][j] = k;
                            changed = true;
                        }
                    }
                }
            }
        }
    } while (changed);

    for (int i = 0; i < n; i++) {
        cout << "Router " << i << "\n";
        for (int j = 0; j < n; j++) {
            if (dist[i][j] >= 16) {
                cout << "Dest " << j << " unreachable\n";
            } else {
                cout << "Dest " << j << " hops " << dist[i][j] << " via " << via[i][j] << "\n";
            }
        }
    }
    return 0;
}
