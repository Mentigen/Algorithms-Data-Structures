#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

void dfs1(int v, const std::vector<std::vector<int>>& graph, std::vector<bool>& visited, std::stack<int>& order) {
    visited[v] = true;
    for (int u : graph[v]) {
        if (!visited[u]) {
            dfs1(u, graph, visited, order);
        }
    }
    order.push(v);
}

void dfs2(int v, const std::vector<std::vector<int>>& revGraph, std::vector<bool>& visited, int component_id, std::vector<int>& component) {
    visited[v] = true;
    component[v] = component_id;
    for (int u : revGraph[v]) {
        if (!visited[u]) {
            dfs2(u, revGraph, visited, component_id, component);
        }
    }
}

int main() {
    int n, m;
    std::cin >> n >> m;
    
    std::vector<std::vector<int>> graph(n);
    std::vector<std::vector<int>> revGraph(n);
    
    for (int i = 0; i < m; i++) {
        int p, q;
        std::cin >> p >> q;
        p--; q--;
        graph[p].push_back(q);
        revGraph[q].push_back(p);
    }
    
    std::vector<bool> visited(n, false);
    std::stack<int> order;
    
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfs1(i, graph, visited, order);
        }
    }
    
    std::fill(visited.begin(), visited.end(), false);
    std::vector<int> component(n);
    int component_count = 0;
    
    while (!order.empty()) {
        int v = order.top();
        order.pop();
        
        if (!visited[v]) {
            dfs2(v, revGraph, visited, component_count, component);
            component_count++;
        }
    }
    
    if (component_count == 1) {
        std::cout << 0 << std::endl;
        return 0;
    }
    
    std::vector<int> outDegree(component_count, 0);
    std::vector<int> inDegree(component_count, 0);
    
    for (int i = 0; i < n; i++) {
        for (int j : graph[i]) {
            if (component[i] != component[j]) {
                outDegree[component[i]]++;
                inDegree[component[j]]++;
            }
        }
    }
    
    std::vector<int> sources, sinks;
    for (int i = 0; i < component_count; i++) {
        if (inDegree[i] == 0) sources.push_back(i);
        if (outDegree[i] == 0) sinks.push_back(i);
    }
    
    int new_roads = std::max(sources.size(), sinks.size());
    
    std::cout << new_roads << std::endl;
    
    std::vector<std::vector<int>> component_nodes(component_count);
    for (int i = 0; i < n; i++) {
        component_nodes[component[i]].push_back(i);
    }
    
    for (int i = 0; i < new_roads; i++) {
        int sink_comp = sinks[i % sinks.size()];
        int source_comp = sources[i % sources.size()];
        
        int from_node = component_nodes[sink_comp][0] + 1; 
        int to_node = component_nodes[source_comp][0] + 1;
        
        std::cout << from_node << " " << to_node << std::endl;
    }
    
    return 0;
}