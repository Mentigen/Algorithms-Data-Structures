#include <iostream>
#include <vector>

#define ll long long

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

int main() {
    fast_io();
    
    ll length;
    std::cin >> length;
    
    std::vector<ll> stats1(3, 0);
    std::vector<ll> stats2(3, 0);
    
    for (ll idx = 0; idx < length; ++idx) {
        ll val;
        std::cin >> val;
        
        stats1[0] += val;
        stats1[1] ^= val;
        stats1[2] += val * val;
    }
    
    for (ll idx = 0; idx < length; ++idx) {
        ll val;
        std::cin >> val;
        
        stats2[0] += val;
        stats2[1] ^= val;
        stats2[2] += val * val;
    }
    
    bool equal = true;
    for (int i = 0; i < 3; ++i) {
        if (stats1[i] != stats2[i]) {
            equal = false;
            break;
        }
    }
    
    std::cout << (equal ? "YES" : "NO");
    
    return 0;
}
