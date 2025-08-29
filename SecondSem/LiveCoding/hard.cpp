#include <iostream>
#include <vector>
#include <algorithm>

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

const int MAX_VERTICES = 100001;

struct BridgeFinder {
    int vertex_count;
    int bridge_count = 0;
    
    std::vector<int> bicomp_parent;
    std::vector<int> conn_root;
    std::vector<int> conn_size;
    std::vector<int> tree_parent;
    std::vector<int> visit_timestamp;
    int current_time = 0;
    
    BridgeFinder(int n) : vertex_count(n) {
        bicomp_parent.resize(n + 1);
        conn_root.resize(n + 1);
        conn_size.resize(n + 1, 1);
        tree_parent.resize(n + 1, -1);
        visit_timestamp.resize(n + 1, 0);
        
        for (int i = 1; i <= n; ++i) {
            bicomp_parent[i] = conn_root[i] = i;
        }
    }
    
    int find_bicomp(int x) {
        if (x == -1) return -1;
        return (bicomp_parent[x] == x) ? x : (bicomp_parent[x] = find_bicomp(bicomp_parent[x]));
    }
    
    int find_component(int x) {
        x = find_bicomp(x);
        return (conn_root[x] == x) ? x : (conn_root[x] = find_component(conn_root[x]));
    }
    
    void set_root(int v) {
        v = find_bicomp(v);
        int root = v;
        int child = -1;
        
        while (v != -1) {
            int p = find_bicomp(tree_parent[v]);
            tree_parent[v] = child;
            conn_root[v] = root;
            child = v;
            v = p;
        }
        
        conn_size[root] = conn_size[child];
    }
    
    void connect_path(int a, int b) {
        ++current_time;
        std::vector<int> path_a, path_b;
        int lowest_common = -1;
        
        while (lowest_common == -1) {
            if (a != -1) {
                a = find_bicomp(a);
                path_a.push_back(a);
                
                if (visit_timestamp[a] == current_time) {
                    lowest_common = a;
                } else {
                    visit_timestamp[a] = current_time;
                    a = tree_parent[a];
                }
            }
            
            if (b != -1 && lowest_common == -1) {
                b = find_bicomp(b);
                path_b.push_back(b);
                
                if (visit_timestamp[b] == current_time) {
                    lowest_common = b;
                } else {
                    visit_timestamp[b] = current_time;
                    b = tree_parent[b];
                }
            }
        }
        
        for (int v : path_a) {
            bicomp_parent[v] = lowest_common;
            if (v == lowest_common) break;
            --bridge_count;
        }
        
        for (int v : path_b) {
            bicomp_parent[v] = lowest_common;
            if (v == lowest_common) break;
            --bridge_count;
        }
    }
    
    void add_edge(int a, int b) {
        a = find_bicomp(a);
        b = find_bicomp(b);
        if (a == b) return;
        
        int ca = find_component(a);
        int cb = find_component(b);
        
        if (ca != cb) {
            ++bridge_count;
            
            if (conn_size[ca] > conn_size[cb]) {
                std::swap(a, b);
                std::swap(ca, cb);
            }
            
            set_root(a);
            tree_parent[a] = b;
            conn_root[a] = b;
            conn_size[cb] += conn_size[a];
        } else {
            connect_path(a, b);
        }
    }
    
    int get_bridge_count() const {
        return bridge_count;
    }
};

int main() {
    fast_io();
    
    int n, m;
    std::cin >> n >> m;
    
    BridgeFinder finder(n);
    
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        finder.add_edge(u, v);
    }
    
    int k;
    std::cin >> k;
    
    for (int i = 0; i < k; ++i) {
        int u, v;
        std::cin >> u >> v;
        finder.add_edge(u, v);
        std::cout << finder.get_bridge_count() << "\n";
    }
    
    return 0;
}