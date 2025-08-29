// O(N log N + M)  O(N + M)
#include <iostream>
#include <vector>
#include <queue>

std::vector<int> topologicalSort(int N, std::vector<std::vector<int>>& adj) {
    std::vector<int> inDegree(N + 1, 0);
    std::vector<int> outDegree(N + 1, 0);
    
    for (int u = 1; u <= N; ++u) {
        for (int v : adj[u]) {
            inDegree[v]++;
            outDegree[u]++;
        }
    }

    std::priority_queue<std::pair<int, int>> q;
    for (int u = 1; u <= N; ++u) {
        if (inDegree[u] == 0) {
            q.push({outDegree[u], u});
        }
    }

    std::vector<int> order;
    while (!q.empty()) {
        int u = q.top().second;
        q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            if (--inDegree[v] == 0) {
                q.push({outDegree[v], v});
            }
        }
    }
    return order;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, M;
    std::cin >> N >> M;

    std::vector<std::vector<int>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int u, v;
        std::cin >> u >> v;
        adj[u].push_back(v);
    }

    std::vector<int> order = topologicalSort(N, adj);

    std::vector<int> title(N + 1);
    for (int i = 0; i < N; ++i) {
        title[order[i]] = i + 1;
    }

    for (int i = 1; i <= N; ++i) {
        std::cout << title[i] << " ";
    }
    std::cout << std::endl;

    return 0;
}
