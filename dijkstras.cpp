#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL<<60);

// Dijkstra with path reconstruction
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cout << "Enter number of nodes (n) and edges (m): ";
    if (!(cin >> n >> m)) return 0;

    vector<vector<pair<int,int>>> adj(n+1);
    cout << "Enter edges (u v w) -- nodes numbered 1.." << n << ":\n";
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        // For undirected graph add both directions.
        // If your graph is directed, comment out the second push_back.
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    int src;
    cout << "Enter source node: ";
    cin >> src;

    // distance and parent arrays
    vector<ll> dist(n+1, INF);
    vector<int> parent(n+1, -1);
    dist[src] = 0;
    parent[src] = -1;

    // min-heap: (distance, node)
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue; // stale entry

        for (auto &e : adj[u]) {
            int v = e.first;
            int w = e.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    cout << "\nShortest distances from node " << src << ":\n";
    for (int i = 1; i <= n; ++i) {
        if (dist[i] == INF) cout << "Node " << i << ": Unreachable\n";
        else cout << "Node " << i << ": " << dist[i] << "\n";
    }

    // Print paths
    cout << "\nShortest paths (from " << src << "):\n";
    for (int i = 1; i <= n; ++i) {
        if (dist[i] == INF) {
            cout << i << ": -\n";
            continue;
        }
        // reconstruct path i <- ... <- src
        vector<int> path;
        for (int v = i; v != -1; v = parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        cout << i << ": ";
        for (size_t k = 0; k < path.size(); ++k) {
            if (k) cout << " -> ";
            cout << path[k];
        }
        cout << "\n";
    }

    return 0;
}
