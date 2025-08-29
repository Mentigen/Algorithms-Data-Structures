// O(N + M)
#include <iostream>
#include <vector>
#include <queue>

int main() {
    int n, m, k;
    std::cin >> n >> m >> k;
    
    std::vector<std::vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    std::vector<int> dist(n + 1, -1);
    std::queue<int> q;
    q.push(1);
    dist[1] = 0;
    
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        
        for (int u : adj[v]) {
            if (dist[u] == -1) {
                dist[u] = dist[v] + 1;
                q.push(u);
            }
        }
    }
    
    std::vector<int> result;
    for (int i = 1; i <= n; i++) {
        if (dist[i] == k) {
            result.push_back(i);
        }
    }
    
    if (result.empty()) {
        std::cout << "NO" << std::endl;
    } else {
        for (int v : result) {
            std::cout << v << std::endl;
        }
    }
    
    return 0;
}
