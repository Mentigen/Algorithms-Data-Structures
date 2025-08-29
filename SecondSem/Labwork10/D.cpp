#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <limits>

struct City {
    int x, y;
};

long long squaredDistance(const City& a, const City& b) {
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
    
    std::vector<bool> visited(n, false);
    std::vector<long long> minDist(n, std::numeric_limits<long long>::max());
    
    double totalLength = 0.0;
    minDist[0] = 0;
    
    for (int i = 0; i < n; i++) {
        int v = -1;
        for (int j = 0; j < n; j++) {
            if (!visited[j] && (v == -1 || minDist[j] < minDist[v])) {
                v = j;
            }
        }
        
        visited[v] = true;
        
        if (minDist[v] > 0) {
            totalLength += std::sqrt(static_cast<double>(minDist[v]));
        }
        
        for (int j = 0; j < n; j++) {
            if (!visited[j]) {
                long long dist = squaredDistance(cities[v], cities[j]);
                if (dist < minDist[j]) {
                    minDist[j] = dist;
                }
            }
        }
    }
    
    std::cout << std::fixed << std::setprecision(5) << totalLength << std::endl;
    
    return 0;
}