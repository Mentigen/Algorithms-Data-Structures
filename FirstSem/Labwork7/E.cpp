#include <iostream> // O(n * log(n)) O(n)
#include <vector>
#include <algorithm>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

int main() {
    fast_io();
    
    int n;
    std::cin >> n;
    
    std::vector<int> a(n);
    for(int i = 0; i < n; i++) {
        std::cin >> a[i];
    }
    
    std::vector<int> dp;
    
    for(int i = 0; i < n; i++) {
        auto it = std::lower_bound(dp.begin(), dp.end(), a[i]);
        if(it == dp.end()) {
            dp.push_back(a[i]);
        } else {
            *it = a[i];
        }
    }
    
    std::cout << dp.size() << "\n";
    
    return 0;
}