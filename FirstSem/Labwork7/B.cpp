#include <iostream> // O(n²) O(1)
#include <string>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

int main() {
    fast_io();
    
    std::string s;
    std::cin >> s;
    
    int freq[26] = {0};
    for(char c : s) {
        freq[c - 'a']++;
    }
    
    double low = 0.0;
    double high = 1.0;
    double range = 1.0;
    
    int total = s.length();
    
    for(char c : s) {
        double symbolLow = 0.0;
        for(int i = 0; i < (c - 'a'); i++) {
            symbolLow += freq[i];
        }
        
        double symbolHigh = symbolLow + freq[c - 'a'];
        
        range = high - low;
        high = low + range * symbolHigh / total;
        low = low + range * symbolLow / total;
    }
    
    std::cout.precision(6);
    std::cout << std::fixed << low;
    
    return 0;
}