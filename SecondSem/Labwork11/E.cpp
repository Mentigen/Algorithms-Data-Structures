#include <iostream>
#include <vector>
#include <string>
#include <queue>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

const int INF = 1e9;

struct Edge {
    int to, cap, flow;
    Edge* rev;
    Edge(int t, int c) : to(t), cap(c), flow(0), rev(nullptr) {}
};

class MaxFlow {
private:
    std::vector<std::vector<Edge*>> graph;
    std::vector<bool> visited;
    int n;
    
public:
    MaxFlow(int nodes) : n(nodes) {
        graph.resize(n);
        visited.resize(n);
    }
    
    ~MaxFlow() {
        for (auto& edges : graph) {
            for (auto edge : edges) {
                delete edge;
            }
        }
    }
    
    void add_edge(int from, int to, int cap) {
        Edge* forward = new Edge(to, cap);
        Edge* backward = new Edge(from, 0);
        
        forward->rev = backward;
        backward->rev = forward;
        
        graph[from].push_back(forward);
        graph[to].push_back(backward);
    }
    
    int bfs(int s, int t, std::vector<Edge*>& parent) {
        for (int i = 0; i < n; i++) {
            visited[i] = false;
            parent[i] = nullptr;
        }
        
        visited[s] = true;
        std::queue<std::pair<int, int>> q;
        q.push({s, INF});
        
        while (!q.empty()) {
            int cur = q.front().first;
            int flow = q.front().second;
            q.pop();
            
            for (Edge* edge : graph[cur]) {
                int next = edge->to;
                if (!visited[next] && edge->cap > edge->flow) {
                    parent[next] = edge;
                    int new_flow = std::min(flow, edge->cap - edge->flow);
                    
                    if (next == t)
                        return new_flow;
                        
                    visited[next] = true;
                    q.push({next, new_flow});
                }
            }
        }
        
        return 0;
    }
    
    int max_flow(int s, int t) {
        int flow = 0;
        std::vector<Edge*> parent(n);
        int new_flow;
        
        while ((new_flow = bfs(s, t, parent))) {
            flow += new_flow;
            int cur = t;
            
            while (cur != s) {
                Edge* edge = parent[cur];
                edge->flow += new_flow;
                edge->rev->flow -= new_flow;
                cur = edge->rev->to;
            }
        }
        
        return flow;
    }
};

int main() {
    fast_io();
    
    int n, m, w, b, g;
    std::cin >> n >> m >> w >> b >> g;
    
    std::vector<std::string> grid(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> grid[i];
    }
    
    int source = n * m;
    int sink = n * m + 1;
    MaxFlow solver(n * m + 2);
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int node = i * m + j;
            
            if (grid[i][j] == 'B') {
                solver.add_edge(source, node, w);
            } else {
                solver.add_edge(node, sink, b);
            }
            
            if (i + 1 < n) {
                int down_node = (i + 1) * m + j;
                solver.add_edge(node, down_node, g);
                solver.add_edge(down_node, node, g);
            }
            
            if (j + 1 < m) {
                int right_node = i * m + (j + 1);
                solver.add_edge(node, right_node, g);
                solver.add_edge(right_node, node, g);
            }
        }
    }
    
    int min_cut = solver.max_flow(source, sink);
    
    std::cout << min_cut << std::endl;
    
    return 0;
}