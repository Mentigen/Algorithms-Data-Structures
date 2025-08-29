// O(N + M log M) (N + M + sort)
// O(N + M + C²) = O(N² + M)
#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>

class SCC {
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<int> order, comp;
    std::vector<bool> used;
    
    void dfs1(int v) {
        used[v] = true;
        for (int u : adj[v]) {
            if (!used[u]) dfs1(u);
        }
        order.push_back(v);
    }
    
    void dfs2(int v, int cl, std::vector<std::vector<int>>& rev) {
        comp[v] = cl;
        for (int u : rev[v]) {
            if (comp[u] == -1) dfs2(u, cl, rev);
        }
    }
    
public:
    SCC(int size) : n(size), adj(size), used(size), comp(size, -1) {}
    
    void addEdge(int a, int b) {
        adj[a].push_back(b);
    }
    
    std::pair<int, std::vector<std::pair<int, int>>> solve() {
        for (int i = 0; i < n; i++) {
            if (!used[i]) dfs1(i);
        }
        std::reverse(order.begin(), order.end());
        
        std::vector<std::vector<int>> rev(n);
        for (int i = 0; i < n; i++) {
            for (int j : adj[i]) {
                rev[j].push_back(i);
            }
        }
        
        int cnt = 0;
        for (int v : order) {
            if (comp[v] == -1) dfs2(v, cnt++, rev);
        }
        
        std::vector<int> min_vert(cnt, n);
        for (int i = 0; i < n; i++) {
            min_vert[comp[i]] = std::min(min_vert[comp[i]], i);
        }
        
        std::vector<std::pair<int, int>> edges;
        std::vector<char> seen(cnt * cnt);
        for (int v = 0; v < n; v++) {
            for (int u : adj[v]) {
                int cv = comp[v], cu = comp[u];
                if (cv != cu && !seen[cv * cnt + cu]) {
                    seen[cv * cnt + cu] = 1;
                    edges.push_back({min_vert[cv], min_vert[cu]});
                }
            }
        }
        
        std::sort(edges.begin(), edges.end());
        return {cnt, edges};
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    int n, m;
    std::cin >> n >> m;
    
    SCC scc(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        std::cin >> a >> b;
        scc.addEdge(a - 1, b - 1);
    }
    
    auto [components, edges] = scc.solve();
    
    std::cout << components << " " << edges.size() << "\n";
    for (const auto& e : edges) {
        std::cout << e.first + 1 << " " << e.second + 1 << "\n";
    }
    
    return 0;
}
