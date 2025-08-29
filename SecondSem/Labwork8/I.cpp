// O(n + m)
#include <iostream>
#include <vector>
#include <algorithm>

struct Graph {
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<bool> used;
    std::vector<bool> in_cycle;
    std::vector<int> cycle;
    bool cycle_found;

    Graph(int n) : n(n), adj(n), used(n), in_cycle(n), cycle_found(false) {}

    void add_edge(int u, int v) {
        adj[u-1].push_back(v-1);
        adj[v-1].push_back(u-1);
    }

    bool is_tree(int v, int parent) {
        if (used[v]) return false;
        used[v] = true;
        
        for (int u : adj[v]) {
            if (u != parent && !in_cycle[u]) {
                if (!is_tree(u, v)) 
                    return false;
            }
        }
        return true;
    }

    void find_cycle(int v, int parent, std::vector<int>& path) {
        if (cycle_found) return;
        used[v] = true;
        path.push_back(v);

        for (int u : adj[v]) {
            if (cycle_found) return;
            if (u == parent) continue;
            
            if (used[u]) {
                auto it = std::find(path.begin(), path.end(), u);
                if (it != path.end() && path.size() - (it - path.begin()) >= 3) {
                    cycle.assign(it, path.end());
                    cycle_found = true;
                }
            } else {
                find_cycle(u, v, path);
            }
        }
        path.pop_back();
    }

    bool check_tree_root(int v, int root, std::vector<bool>& visited, std::vector<int>& tree_root) {
        if (visited[v]) return tree_root[v] == root;
        visited[v] = true;
        tree_root[v] = root;
        
        for (int u : adj[v]) {
            if (!in_cycle[u]) {
                if (!check_tree_root(u, root, visited, tree_root))
                    return false;
            }
        }
        return true;
    }

    bool is_hydra() {
        std::vector<int> path;
        used.assign(n, false);
        
        for (int v = 0; v < n && !cycle_found; ++v) {
            if (!used[v]) {
                path.clear();
                find_cycle(v, -1, path);
            }
        }

        if (!cycle_found || cycle.size() < 3) return false;

        std::fill(in_cycle.begin(), in_cycle.end(), false);
        for (int v : cycle) in_cycle[v] = true;

        std::vector<bool> visited(n, false);
        std::vector<int> tree_root(n, -1);
        
        for (int v : cycle) {
            for (int u : adj[v]) {
                if (!in_cycle[u]) {
                    if (!check_tree_root(u, v, visited, tree_root))
                        return false;
                }
            }
        }

        for (int i = 0; i < n; i++) {
            if (!in_cycle[i] && !visited[i])
                return false;
        }

        return true;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    int n, m;
    std::cin >> n >> m;
    
    Graph g(n);
    for (int i = 0; i < m; ++i) {
        int x, y;
        std::cin >> x >> y;
        g.add_edge(x, y);
    }
    
    std::cout << (g.is_hydra() ? "ARCHIMEDES" : "EUCLID") << "\n";
    return 0;
}
