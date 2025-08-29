#include <iostream> // O(n³) O(n + m)
#include <vector>

class Arbitrage {
private:
    struct Edge {
        int to;
        double rate;
        double fee;
    };
    
    int n;
    int s;
    double v;
    std::vector<std::vector<Edge>> graph;
    
public:
    Arbitrage(int n, int s, double v, int m) 
        : n(n), s(s), v(v) {
        graph.resize(n + 1);
        
        for (int i = 0; i < m; ++i) {
            int from, to;
            double r1, c1, r2, c2;
            std::cin >> from >> to >> r1 >> c1 >> r2 >> c2;
            
            graph[from].push_back({to, r1, c1});
            graph[to].push_back({from, r2, c2});
        }
    }
    
    bool canProfit() {
        std::vector<double> money(n + 1, 0.0);
        money[s] = v;
        
        for (int i = 0; i < n - 1; ++i) {
            bool changed = false;
            
            for (int from = 1; from <= n; ++from) {
                if (money[from] <= 0) continue; 
                
                for (const auto& edge : graph[from]) {
                    double result = (money[from] - edge.fee) * edge.rate;
                    
                    if (result > 0 && result > money[edge.to]) {
                        money[edge.to] = result;
                        changed = true;
                    }
                }
            }
            
            if (!changed) break; 
        }
        
        for (int from = 1; from <= n; ++from) {
            if (money[from] <= 0) continue;
            
            for (const auto& edge : graph[from]) {
                double result = (money[from] - edge.fee) * edge.rate;
                
                if (result > money[edge.to]) {
                    return true; 
                }
            }
        }
        
        return false;
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    int n, m, s;
    double v;
    std::cin >> n >> m >> s >> v;
    
    Arbitrage arb(n, s, v, m);
    
    std::cout << (arb.canProfit() ? "YES" : "NO");
    
    return 0;
}
