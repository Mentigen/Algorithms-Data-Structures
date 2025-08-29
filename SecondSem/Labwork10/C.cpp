#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>

struct City {
    int x, y;
};

struct Edge {
    int u, v;
    long long dist_squared;
    
    bool operator<(const Edge& other) const {
        return dist_squared < other.dist_squared;
    }
};

class DisjointSet {
private:
    std::vector<int> parent, rank;
    
public:
    DisjointSet(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }
    
    int find(int u) {
        if (u != parent[u]) {
            parent[u] = find(parent[u]);
        }
        return parent[u];
    }
    
    void merge(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v) return;
        
        if (rank[u] < rank[v]) {
            parent[u] = v;
        } else {
            parent[v] = u;
            if (rank[u] == rank[v]) {
                rank[u]++;
            }
        }
    }
};

long long calculateSquaredDistance(const City& a, const City& b) {
    long long dx = a.x - b.x;
    long long dy = a.y - b.y;
    return dx * dx + dy * dy;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    int n;
    std::cin >> n;
    
    std::vector<City> cities(n);
    for (int i = 0; i < n; i++) {
        std::cin >> cities[i].x >> cities[i].y;
    }
    
    std::vector<Edge> edges;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            Edge e;
            e.u = i;
            e.v = j;
            e.dist_squared = calculateSquaredDistance(cities[i], cities[j]);
            edges.push_back(e);
        }
    }
    
    std::sort(edges.begin(), edges.end());
    
    DisjointSet ds(n);
    std::vector<std::pair<int, int>> mst_edges;
    double total_distance = 0.0;
    
    for (const Edge& e : edges) {
        if (ds.find(e.u) != ds.find(e.v)) {
            ds.merge(e.u, e.v);
            mst_edges.push_back({e.u + 1, e.v + 1});
            total_distance += std::sqrt(static_cast<double>(e.dist_squared));
            
            if (mst_edges.size() == n - 1) {
                break;
            }
        }
    }
    
    std::cout << std::fixed << std::setprecision(6) << total_distance << std::endl;
    std::cout << mst_edges.size() << std::endl;
    for (const auto& edge : mst_edges) {
        std::cout << edge.first << " " << edge.second << std::endl;
    }
    
    return 0;
}