#include <iostream>
#include <vector>
#include <algorithm>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct Edge {
    int from, to, weight;

    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

class DSU {
private:
    std::vector<int> parent;
    std::vector<int> rank;

public:
    DSU(int n) {
        parent.resize(n + 1);
        rank.resize(n + 1, 0);
        for (int i = 1; i <= n; i++) {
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
        if (rootX == rootY) return;
        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }

    bool connected(int x, int y) {
        return find(x) == find(y);
    }
};

void KraskalMST(std::vector<Edge>& edges, int n) {
    DSU dsu(n);

    std::sort(edges.begin(), edges.end());

    int totalCost = 0;

    for (const Edge& edge : edges) {
        if (!dsu.connected(edge.from, edge.to)) {
            totalCost += edge.weight;
            dsu.unite(edge.from, edge.to);
        }
    }

    std::cout << totalCost << std::endl;
}

void read(std::vector<Edge>& edges, int m) {
    for (int i = 0; i < m; i++) {
        int from, to, weight;
        std::cin >> from >> to >> weight;
        edges.push_back({from, to, weight});
    }
}

int main() {
    fast_io();
    
    int n, m; 
    std::cin >> n >> m;

    std::vector<Edge> edges;
    read(edges, m);

    KraskalMST(edges, n);
    
    return 0;
}