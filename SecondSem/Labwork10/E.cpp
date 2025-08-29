#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

struct Edge {
    int to;
    long long cost;
    
    Edge(int t, long long c) : to(t), cost(c) {}
    
    bool operator<(const Edge& other) const {
        return cost > other.cost;
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    int n;
    std::cin >> n;
    
    std::vector<std::pair<int, int>> cities(n);
    for (int i = 0; i < n; i++) {
        std::cin >> cities[i].first >> cities[i].second;
    }
    
    std::vector<long long> powerStationCost(n);
    for (int i = 0; i < n; i++) {
        std::cin >> powerStationCost[i];
    }
    
    std::vector<long long> complexityFactor(n);
    for (int i = 0; i < n; i++) {
        std::cin >> complexityFactor[i];
    }
    
    std::vector<bool> mstSet(n, false);
    std::vector<long long> key(n);
    std::vector<int> parent(n, -1);
    
    for (int i = 0; i < n; i++) {
        key[i] = powerStationCost[i];
    }
    
    std::priority_queue<Edge> pq;
    for (int i = 0; i < n; i++) {
        pq.push(Edge(i, key[i]));
    }
    
    long long totalCost = 0;
    std::vector<int> powerStations;
    std::vector<std::pair<int, int>> connections;
    
    while (!pq.empty()) {
        int u = pq.top().to;
        pq.pop();
        
        if (mstSet[u]) continue;
        
        mstSet[u] = true;
        totalCost += key[u];
        
        if (parent[u] == -1) {
            powerStations.push_back(u + 1);
        } else {
            connections.push_back({parent[u] + 1, u + 1});
        }
        
        for (int v = 0; v < n; v++) {
            if (!mstSet[v]) {
                int x1 = cities[u].first, y1 = cities[u].second;
                int x2 = cities[v].first, y2 = cities[v].second;
                long long lineCost = (abs(x1 - x2) + abs(y1 - y2)) * (complexityFactor[u] + complexityFactor[v]);
                
                if (lineCost < key[v]) {
                    key[v] = lineCost;
                    parent[v] = u;
                    pq.push(Edge(v, key[v]));
                }
            }
        }
    }
    
    std::cout << totalCost << std::endl;
    std::cout << powerStations.size() << std::endl;
    for (size_t i = 0; i < powerStations.size(); i++) {
        std::cout << powerStations[i];
        if (i < powerStations.size() - 1) std::cout << " ";
    }
    std::cout << std::endl;
    
    std::cout << connections.size() << std::endl;
    for (const auto& conn : connections) {
        std::cout << conn.first << " " << conn.second << std::endl;
    }
    
    return 0;
}