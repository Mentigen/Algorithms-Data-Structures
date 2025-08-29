#include <iostream> // O(n² + m) O(n²)
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;
    
    std::vector<std::tuple<int, int, int>> edges;
    
    for (int i = 1; i < n; ++i) {
        edges.emplace_back(i, i+1, 0);
    }
    
    int edgesAdded = n - 1;
    
    for (int i = 3; i <= n && edgesAdded < m; ++i) {
        edges.emplace_back(1, i, i - 2);
        edgesAdded++;
    }
    
    for (int i = 2; i < n && edgesAdded < m; ++i) {
        for (int j = i + 2; j <= n && edgesAdded < m; ++j) {
            edges.emplace_back(i, j, j - i - 1);
            edgesAdded++;
        }
    }
    
    for (const auto& [a, b, w] : edges) {
        std::cout << a << " " << b << " " << w << std::endl;
    }
    
    return 0;
}
