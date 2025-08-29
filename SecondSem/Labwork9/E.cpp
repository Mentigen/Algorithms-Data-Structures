#include <iostream> // O(V * E) O(V + E)
#include <limits>
#include <queue>
#include <vector>

int main() {
    int vertexCount, edgeCount, startVertex;
    std::cin >> vertexCount >> edgeCount >> startVertex;
    startVertex--; 
    
    std::vector<std::vector<std::pair<int, long long>>> graph(vertexCount);
    
    for (int i = 0; i < edgeCount; i++) {
        int from, to;
        long long weight;
        std::cin >> from >> to >> weight;
        from--; to--; 
        graph[from].push_back({to, weight});
    }
    
    std::vector<long long> distance(vertexCount, std::numeric_limits<long long>::max());
    std::vector<bool> affectedByNegativeCycle(vertexCount, false);
    distance[startVertex] = 0;
    
    for (int iteration = 0; iteration < vertexCount - 1; iteration++) {
        for (int node = 0; node < vertexCount; node++) {
            if (distance[node] == std::numeric_limits<long long>::max()) 
                continue;
            
            for (const auto& edge : graph[node]) {
                int neighbor = edge.first;
                long long weight = edge.second;
                
                if (distance[node] + weight < distance[neighbor]) {
                    distance[neighbor] = distance[node] + weight;
                }
            }
        }
    }
    
    for (int iteration = 0; iteration < vertexCount; iteration++) {
        for (int node = 0; node < vertexCount; node++) {
            if (distance[node] == std::numeric_limits<long long>::max())
                continue;
                
            for (const auto& [neighbor, weight] : graph[node]) {
                if (distance[node] + weight < distance[neighbor]) {
                    distance[neighbor] = std::numeric_limits<long long>::min();
                    affectedByNegativeCycle[neighbor] = true;
                }
            }
        }
    }
    
    std::queue<int> bfsQueue;
    
    for (int node = 0; node < vertexCount; node++) {
        if (affectedByNegativeCycle[node]) {
            bfsQueue.push(node);
        }
    }
    
    while (!bfsQueue.empty()) {
        int current = bfsQueue.front();
        bfsQueue.pop();
        
        for (const auto& [neighbor, _] : graph[current]) {
            if (!affectedByNegativeCycle[neighbor]) {
                affectedByNegativeCycle[neighbor] = true;
                bfsQueue.push(neighbor);
            }
        }
    }
    
    for (int node = 0; node < vertexCount; node++) {
        if (distance[node] == std::numeric_limits<long long>::max()) {
            std::cout << "*\n";
        } else if (affectedByNegativeCycle[node]) {
            std::cout << "-\n";
        } else {
            std::cout << distance[node] << "\n";
        }
    }
    
    return 0;
}
