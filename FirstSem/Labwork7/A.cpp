#include <iostream> // O(n * m) O(m)
#include <vector>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

int main() {
    fast_io();
    
    int n, m;
    std::cin >> n >> m;
    
    std::vector<char> row(m);
    std::vector<int> prev(m);
    std::vector<int> curr(m);
    
    int maxSize = 0;
    int bestRow = 0;
    int bestCol = 0;
    
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            std::cin >> row[j];
            
            if(j == 0) {
                curr[j] = (row[j] == '5') ? 1 : 0;
            } else if(i == 0) {
                curr[j] = (row[j] == '5') ? 1 : 0;
            } else if(row[j] == '5') {
                curr[j] = std::min(std::min(prev[j], prev[j-1]), curr[j-1]) + 1;
            } else {
                curr[j] = 0;
            }
            
            if(curr[j] >= maxSize) {
                int newRow = i - curr[j] + 1;
                int newCol = j - curr[j] + 1;
                
                if(curr[j] > maxSize || 
                   (newRow > bestRow) || 
                   (newRow == bestRow && newCol > bestCol)) {
                    maxSize = curr[j];
                    bestRow = newRow;
                    bestCol = newCol;
                }
            }
        }
        prev = curr;
    }
    
    std::cout << maxSize << " " << bestRow + 1 << " " << bestCol + 1;
    return 0;
}