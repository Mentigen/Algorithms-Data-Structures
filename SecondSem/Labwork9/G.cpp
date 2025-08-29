#include <iostream> // O(N³) O(N²)
#include <vector>
#include <algorithm>
#include <climits>

int main() {
    int n;
    std::cin >> n;
    
    std::vector<std::vector<int>> dist(n, std::vector<int>(n));
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cin >> dist[i][j];
            if (dist[i][j] == -1) {
                dist[i][j] = INT_MAX / 2;
            }
        }
    }
    
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (dist[i][k] < INT_MAX / 2 && dist[k][j] < INT_MAX / 2) {
                    dist[i][j] = std::min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }
    
    int diameter = 0;
    std::vector<int> eccentricity(n, 0);
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i != j) {
                eccentricity[i] = std::max(eccentricity[i], dist[i][j]);
                diameter = std::max(diameter, dist[i][j]);
            }
        }
    }
    
    int radius = *std::min_element(eccentricity.begin(), eccentricity.end());
    
    std::cout << diameter << std::endl;
    std::cout << radius << std::endl;
    
    return 0;
}