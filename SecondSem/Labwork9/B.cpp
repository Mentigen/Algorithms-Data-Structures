#include <iostream> // O((N + M) * log N) O(N + M)
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

int main() {
    int N, M;
    std::cin >> N >> M;
    int S, F;
    std::cin >> S >> F;
    S--; F--;

    std::vector<std::vector<std::pair<int, int>>> graph(N);
    for (int i = 0; i < M; i++) {
        int b, e, w;
        std::cin >> b >> e >> w;
        b--; e--;
        graph[b].emplace_back(e, w);
        graph[e].emplace_back(b, w);
    }

    std::vector<int> dist(N, std::numeric_limits<int>::max());
    std::vector<int> prev(N, -1);
    dist[S] = 0;

    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;
    pq.push({0, S});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;

        for (const auto& edge : graph[u]) {
            int v = edge.first;
            int weight = edge.second;
            int newDist = d + weight;

            if (newDist < dist[v]) {
                dist[v] = newDist;
                prev[v] = u;
                pq.push({newDist, v});
            }
        }
    }

    if (dist[F] == std::numeric_limits<int>::max()) {
        std::cout << -1 << std::endl;
    } else {
        std::cout << dist[F] << std::endl;
        std::vector<int> path;
        for (int at = F; at != -1; at = prev[at]) {
            path.push_back(at + 1);
        }
        std::reverse(path.begin(), path.end());
        for (int city : path) {
            std::cout << city << " ";
        }
        std::cout << std::endl;
    }

    return 0;
}
