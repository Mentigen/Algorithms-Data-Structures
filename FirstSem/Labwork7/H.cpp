#include <iostream> // O(2^n) O(2^n)
#include <vector>
#include <string>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

std::vector<std::string> grayCode(int n) {
    if (n <= 0) {
        return std::vector<std::string>();
    }
    
    std::vector<std::string> result = {"0", "1"};
    
    for (int i = 2; i <= n; i++) {
        int currentSize = result.size();
        
        for (int j = currentSize - 1; j >= 0; j--) {
            result.push_back(result[j]);
        }
        
        for (int j = 0; j < currentSize; j++) {
            result[j] = "0" + result[j];
        }
        
        for (int j = currentSize; j < result.size(); j++) {
            result[j] = "1" + result[j];
        }
    }
    
    return result;
}

int main() {
    fast_io();
    
    int n;
    std::cin >> n;
    
    std::vector<std::string> codes = grayCode(n);
    
    for (const std::string& code : codes) {
        std::cout << code << std::endl;
    }
    
    return 0;
}