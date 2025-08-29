#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

const int INF = 1e9;

struct Edge {
    int to;
    int capacity;
    int flow;
    int index;
};

int maxFlow(std::vector<std::vector<Edge>>& graph, int source, int sink) {
    int n = graph.size();
    int flow = 0;
    
    while (true) {
        std::vector<int> parent(n, -1);
        std::vector<int> edgeIndex(n, -1);
        std::queue<int> q;
        
        q.push(source);
        parent[source] = source;
        
        while (!q.empty() && parent[sink] == -1) {
            int u = q.front();
            q.pop();
            
            for (int i = 0; i < graph[u].size(); i++) {
                Edge& e = graph[u][i];
                if (parent[e.to] == -1 && e.capacity > e.flow) {
                    parent[e.to] = u;
                    edgeIndex[e.to] = i;
                    q.push(e.to);
                }
            }
        }
        
        if (parent[sink] == -1) break;
        
        int minFlow = INF;
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            Edge& e = graph[u][edgeIndex[v]];
            minFlow = std::min(minFlow, e.capacity - e.flow);
        }
        
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            Edge& e = graph[u][edgeIndex[v]];
            e.flow += minFlow;
            
            Edge& backEdge = graph[e.to][e.index];
            backEdge.flow -= minFlow;
        }
        
        flow += minFlow;
    }
    
    return flow;
}

void addEdge(std::vector<std::vector<Edge>>& graph, int from, int to, int capacity) {
    graph[from].push_back({to, capacity, 0, (int)graph[to].size()});
    graph[to].push_back({from, 0, 0, (int)graph[from].size() - 1});
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    int n, m;
    std::cin >> n >> m;
    
    std::vector<std::vector<Edge>> graph(n + 2);
    int source = 0;
    int sink = n + 1;
    
    for (int i = 1; i <= n; i++) {
        int type;
        std::cin >> type;
        
        if (type == 1) {
            addEdge(graph, source, i, 1);
        } else {
            addEdge(graph, i, sink, 1);
        }
    }
    
    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;
        addEdge(graph, u, v, 1);
        addEdge(graph, v, u, 1);
    }
    
    int result = maxFlow(graph, source, sink);
    std::cout << result << "\n";
    
    return 0;
}
