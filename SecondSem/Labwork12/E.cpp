#include <iostream>
#include <vector>

const int RANGE = 10000000;

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

int countPairs(const std::vector<int>& sequence) {
    std::vector<int> frequency(2 * RANGE + 1, 0);
    int pairCount = 0;
    
    for (size_t idx = 0; idx < sequence.size(); ++idx) {
        int value = sequence[idx];
        int adjustedDiff = value - idx + RANGE;
        
        pairCount += frequency[adjustedDiff];
        ++frequency[adjustedDiff];
    }
    
    return pairCount;
}

int main() {
    fast_io();
    
    int length;
    std::cin >> length;
    
    std::vector<int> data(length);
    for (auto& element : data) {
        std::cin >> element;
    }
    
    std::cout << countPairs(data);
    
    return 0;
}
