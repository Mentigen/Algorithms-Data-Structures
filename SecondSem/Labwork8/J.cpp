// O(m² log m) O(m)
#include <algorithm>
#include <iostream>
#include <vector>

class Graph {
private:
    struct Edge {
        int u, v;
        int lo, hi;
    };

    class DSU {
        std::vector<int> p, r;
    public:
        DSU(int n) : p(n), r(n, 0) {
            for (int i = 0; i < n; i++) 
                p[i] = i;
        }

        int find(int x) {
            return p[x] == x ? x : (p[x] = find(p[x]));
        }

        void merge(int a, int b) {
            a = find(a);
            b = find(b);
            
            if (a == b) return;
            
            if (r[a] < r[b])
                std::swap(a, b);
                
            p[b] = a;
            if (r[a] == r[b])
                r[a]++;
        }
    };

    int n, m;
    std::vector<Edge> edges;
    
public:
    Graph(int n, int m) : n(n), m(m) {
        edges.resize(m);
    }
    
    void read() {
        for (int i = 0; i < m; i++) {
            std::cin >> edges[i].u >> edges[i].v;
        }
        
        for (int i = 0; i < m; i++) {
            std::cin >> edges[i].lo >> edges[i].hi;
        }
    }
    
    int solve() {
        std::vector<int> mins;
        for (const auto& e : edges) {
            mins.push_back(e.lo);
        }
        
        std::sort(mins.begin(), mins.end());
        mins.erase(std::unique(mins.begin(), mins.end()), mins.end());
        
        int best = 0;
        bool ok = false;
        
        for (int min_val : mins) {
            std::vector<std::pair<int, int>> valid;
            
            for (int i = 0; i < m; i++) {
                if (edges[i].lo <= min_val && edges[i].hi >= min_val) {
                    valid.push_back({edges[i].hi, i});
                }
            }
            
            std::sort(valid.begin(), valid.end(),
                [](const auto& a, const auto& b) {
                    return a.first > b.first;
                });
            
            DSU dsu(n + 1);
            int max_val = -1;
            
            for (const auto& [hi, idx] : valid) {
                dsu.merge(edges[idx].u, edges[idx].v);
                
                if (dsu.find(1) == dsu.find(n)) {
                    max_val = hi;
                    break;
                }
            }
            
            if (max_val >= min_val) {
                ok = true;
                best = std::max(best, max_val - min_val + 1);
            }
        }
        
        return ok ? best : -1;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    int n, m;
    std::cin >> n >> m;
    
    Graph g(n, m);
    g.read();
    
    std::cout << g.solve() << "\n";
    
    return 0;
}
