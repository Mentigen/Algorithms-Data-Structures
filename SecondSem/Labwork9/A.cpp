#include <iostream> // O(V² * log V) O(V²)
#include <vector>
#include <queue>
#include <limits>

int main() {
    int N, S, F;
    std::cin >> N >> S >> F;

    S--; F--;
    std::vector<std::vector<int>> graph(N, std::vector<int>(N));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            std::cin >> graph[i][j];
        }
    }

    std::vector<int> dist(N, std::numeric_limits<int>::max());

    dist[S] = 0;
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;

    pq.push({0, S});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;

        for (int v = 0; v < N; v++) {
            if (graph[u][v] != -1) {
                int newDist = d + graph[u][v];
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    pq.push({newDist, v});
                }
            }
        }
    }

    std::cout << (dist[F] == std::numeric_limits<int>::max() ? -1 : dist[F]) << std::endl;

    return 0;
}
