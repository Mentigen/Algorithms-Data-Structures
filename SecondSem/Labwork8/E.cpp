// O(n + m) 

#include <iostream>
#include <vector>

class Graph {
private:
    std::vector<std::vector<int>> adj;
    std::vector<int> color;
    bool has_cycle;

    void dfs(int v, int parent) {
        color[v] = 1;

        for (int u : adj[v]) {
            if (u != parent) {
                if (color[u] == 0) {
                    dfs(u, v);
                } else if (color[u] == 1) {
                    has_cycle = true;
                }
            }
        }

        color[v] = 2;
    }

public:
    Graph(int n) : adj(n + 1), color(n + 1), has_cycle(false) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    bool findCycle() {
        for (int i = 1; i < adj.size(); ++i) {
            if (color[i] == 0) {
                dfs(i, -1);
            }
        }
        return has_cycle;
    }
};

int main() {
    int n, m;
    std::cin >> n >> m;
    
    Graph g(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;
        g.addEdge(u, v);
    }

    std::cout << (g.findCycle() ? "YES" : "NO") << std::endl;
    
    return 0;
}
