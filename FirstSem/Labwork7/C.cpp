#include <iostream> //  O(n * k² * m) O(m + k)
#include <vector>
#include <algorithm>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

int main() {
    fast_io();
    
    int n, m;
    std::cin >> n >> m;
    
    std::vector<long long> dp(m + 1, 0);
    
    for (int i = 0; i < n; ++i) {
        int k;
        std::cin >> k;
        std::vector<long long> row(k);
        for (auto& x : row) {
            std::cin >> x;
        }
        
        std::vector<long long> prefix(k + 1, 0);
        for (int l = 0; l < k; ++l) {
            prefix[l + 1] = prefix[l] + row[l];
        }
        
        std::vector<long long> suffix(k + 1, 0);
        for (int r = k - 1; r >= 0; --r) {
            suffix[k - r] = suffix[k - r - 1] + row[r];
        }
        
        int max_t = std::min(k, m);
        std::vector<long long> best(max_t + 1, 0);
        for (int t = 1; t <= max_t; ++t) {
            for (int l = 0; l <= t; ++l) {
                int r = t - l;
                if (l + r > k) continue;
                long long current = prefix[l] + suffix[r];
                if (current > best[t]) {
                    best[t] = current;
                }
            }
        }
        
        for (int j = m; j >= 0; --j) {
            for (int t = 1; t <= std::min((int)best.size() - 1, j); ++t) {
                dp[j] = std::max(dp[j], dp[j - t] + best[t]);
            }
        }
    }
    
    std::cout << dp[m] << "\n";
    
    return 0;
}
