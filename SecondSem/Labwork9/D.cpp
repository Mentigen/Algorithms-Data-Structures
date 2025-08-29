#include <iostream> // O(n * m) O(n + m)
#include <vector>
#include <limits>

int main() {
    int n, m;
    std::cin >> n >> m;

    std::vector<std::tuple<int, int, int>> edges;
    for (int i = 0; i < m; i++) {
        int a, b, w;
        std::cin >> a >> b >> w;
        edges.emplace_back(a - 1, b - 1, w);
    }

    std::vector<long long> dist(n, std::numeric_limits<long long>::min());
    dist[0] = 0;

    for (int i = 0; i < n - 1; i++) {
        for (const auto& [a, b, w] : edges) {
            if (dist[a] != std::numeric_limits<long long>::min() && dist[a] + w > dist[b]) {
                dist[b] = dist[a] + w;
            }
        }
    }

    bool hasNegativeCycle = false;
    for (const auto& [a, b, w] : edges) {
        if (dist[a] != std::numeric_limits<long long>::min() && dist[a] + w > dist[b]) {
            dist[b] = std::numeric_limits<long long>::max();
            hasNegativeCycle = true;
        }
    }

    if (hasNegativeCycle) {
        for (const auto& [a, b, w] : edges) {
            if (dist[a] == std::numeric_limits<long long>::max()) {
                dist[b] = std::numeric_limits<long long>::max();
            }
        }
    }

    if (dist[n - 1] == std::numeric_limits<long long>::min()) {
        std::cout << ":(" << std::endl;
    } else if (dist[n - 1] == std::numeric_limits<long long>::max()) {
        std::cout << ":)" << std::endl;
    } else {
        std::cout << dist[n - 1] << std::endl;
    }

    return 0;
}
