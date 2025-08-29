//  O(N + M × α(N)) O(N)
#include <iostream>
#include <vector>

class DSU {
private:
    std::vector<int> parent;
    std::vector<int> rank;

public:
    DSU(int n) {
        parent.resize(n + 1);
        rank.resize(n + 1, 1);
        for (int i = 1; i <= n; ++i) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            if (rank[rootX] < rank[rootY]) {
                std::swap(rootX, rootY);
            }
            parent[rootY] = rootX;
            if (rank[rootX] == rank[rootY]) {
                rank[rootX]++;
            }
        }
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, M;
    std::cin >> N >> M;

    DSU dsu(N);

    for (int i = 0; i < M; ++i) {
        int u, v;
        std::cin >> u >> v;
        dsu.unite(u, v);
    }

    std::vector<bool> visited(N + 1, false);
    int components = 0;

    for (int i = 1; i <= N; ++i) {
        int root = dsu.find(i);
        if (!visited[root]) {
            visited[root] = true;
            components++;
        }
    }

    std::cout << components << std::endl;

    return 0;
}
