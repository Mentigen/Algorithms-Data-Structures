#include <iostream>
#include <vector>
#include <queue>

const int INF = 1000000001;

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct Edge {
    int to;
    int residual;
    int reverse;
};

int findMaxFlow(std::vector<std::vector<Edge>>& graph, int source, int sink) {
    int vertexCount = graph.size();
    int totalFlow = 0;
    
    while (true) {
        std::vector<int> parent(vertexCount, -1);
        std::vector<int> edgeIndex(vertexCount, -1);
        std::queue<int> q;
        
        q.push(source);
        parent[source] = source;
        
        while (!q.empty() && parent[sink] == -1) {
            int current = q.front();
            q.pop();
            
            for (int i = 0; i < graph[current].size(); i++) {
                int next = graph[current][i].to;
                
                if (parent[next] == -1 && graph[current][i].residual > 0) {
                    parent[next] = current;
                    edgeIndex[next] = i;
                    q.push(next);
                }
            }
        }
        
        if (parent[sink] == -1) break;
        
        int pathFlow = INF;
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            int edge = edgeIndex[v];
            pathFlow = std::min(pathFlow, graph[u][edge].residual);
        }
        
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            int edge = edgeIndex[v];
            graph[u][edge].residual -= pathFlow;
            graph[v][graph[u][edge].reverse].residual += pathFlow;
        }
        
        totalFlow += pathFlow;
    }
    
    return totalFlow;
}

void addEdge(std::vector<std::vector<Edge>>& graph, int from, int to, int capacity) {
    int idx1 = graph[from].size();
    int idx2 = graph[to].size();
    
    graph[from].push_back({to, capacity, idx2});
    graph[to].push_back({from, 0, idx1});
}

int main() {
    fast_io();
    
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, M, P;
    std::cin >> N >> M >> P;
    
    std::vector<std::pair<int, std::vector<int>>> deliveries(N);
    for (int i = 0; i < N; i++) {
        int cost, moduleCount;
        std::cin >> cost >> moduleCount;
        
        std::vector<int> modules(moduleCount);
        for (int j = 0; j < moduleCount; j++) {
            std::cin >> modules[j];
        }
        
        deliveries[i] = {cost, modules};
    }
    
    std::vector<int> moduleCosts(M);
    for (int i = 0; i < M; i++) {
        std::cin >> moduleCosts[i];
    }
    
    std::vector<std::tuple<int, int, int>> deals(P);
    for (int i = 0; i < P; i++) {
        int module1, module2, totalPrice;
        std::cin >> module1 >> module2 >> totalPrice;
        deals[i] = {module1, module2, totalPrice};
    }
    
    const int SOURCE = 0;
    const int DELIVERY_START = 1;
    const int DEALS_START = DELIVERY_START + N;
    const int MODULE_START = DEALS_START + P;
    const int SINK = MODULE_START + M;
    const int TOTAL_VERTICES = SINK + 1;
    
    std::vector<std::vector<Edge>> graph(TOTAL_VERTICES);
    int totalPositiveValue = 0;
    
    for (int i = 0; i < N; i++) {
        int profit = deliveries[i].first;
        int deliveryNode = DELIVERY_START + i;
        
        if (profit > 0) {
            addEdge(graph, SOURCE, deliveryNode, profit);
            totalPositiveValue += profit;
        } else {
            addEdge(graph, deliveryNode, SINK, -profit);
        }
        
        for (int module : deliveries[i].second) {
            int moduleNode = MODULE_START + module - 1;
            addEdge(graph, deliveryNode, moduleNode, INF);
        }
    }
    
    for (int i = 0; i < P; i++) {
        int module1, module2, totalPrice;
        std::tie(module1, module2, totalPrice) = deals[i];
        
        int benefit = moduleCosts[module1-1] + moduleCosts[module2-1] - totalPrice;
        if (benefit <= 0) continue;
        
        int dealNode = DEALS_START + i;
        addEdge(graph, SOURCE, dealNode, benefit);
        totalPositiveValue += benefit;
        
        addEdge(graph, dealNode, MODULE_START + module1 - 1, INF);
        addEdge(graph, dealNode, MODULE_START + module2 - 1, INF);
    }
    
    for (int i = 0; i < M; i++) {
        addEdge(graph, MODULE_START + i, SINK, moduleCosts[i]);
    }
    
    int maxFlow = findMaxFlow(graph, SOURCE, SINK);
    int result = totalPositiveValue - maxFlow;
    
    std::cout << result << "\n";
    
    return 0;
}
