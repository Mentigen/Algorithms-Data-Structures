#include <iostream> // O(m * log m) O(m)
#include <vector>
#include <set>
#include <algorithm>
#include <climits>

class Solver {
private:
    long long h;
    long long a, b, c;
    
    long long gcd(long long x, long long y) {
        if (y == 0) return x;
        return gcd(y, x % y);
    }
    
    long long calcGcd(std::vector<long long> nums) {
        long long res = nums[0];
        for (size_t i = 1; i < nums.size(); i++) {
            res = gcd(res, nums[i]);
        }
        return res;
    }
    
public:
    Solver(long long height, long long step1, long long step2, long long step3) 
        : h(height), a(step1), b(step2), c(step3) {}
    
    long long solve() {
        if (h <= 0) return 0;
        
        long long d = calcGcd({a, b, c});
        long long na = a / d;
        long long nb = b / d;
        long long nc = c / d;
        long long nh = (h - 1) / d;
        
        if (nh < 0) return 0;
        
        long long m = std::min({na, nb, nc});
        
        std::vector<long long> mins(m, LLONG_MAX);
        mins[0] = 0;
        
        std::set<std::pair<long long, long long>> pos;
        pos.insert({0, 0});
        
        while (!pos.empty()) {
            auto [steps, curr] = *pos.begin();
            pos.erase(pos.begin());
            
            if (curr > nh) continue;
            
            std::vector<long long> jumps = {na, nb, nc};
            for (long long j : jumps) {
                long long next = curr + j;
                if (next > nh) continue;
                
                long long r = next % m;
                if (mins[r] > next) {
                    pos.erase({mins[r], mins[r]});
                    mins[r] = next;
                    pos.insert({next, next});
                }
            }
        }
        
        long long count = 0;
        for (long long r = 0; r < m; r++) {
            if (mins[r] <= nh) {
                count += (nh - mins[r]) / m + 1;
            }
        }
        
        return count;
    }
};

int main() {
    long long h, a, b, c;
    std::cin >> h >> a >> b >> c;
    
    Solver solver(h, a, b, c);
    std::cout << solver.solve() << std::endl;
    
    return 0;
}