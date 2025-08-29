#include <iostream>
#include <vector>
#include <queue>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

int main() {
    fast_io();
    
    int n, s, m;
    std::cin >> n >> s >> m;
    
    std::vector<std::vector<int>> rev_graph(n + 1);
    
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        rev_graph[b].push_back(a);
    }
    
    std::vector<int> distance(n + 1, -1); 
    std::queue<int> q;
    
    distance[s] = 0; 
    q.push(s);
    
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        
        for (int neighbor : rev_graph[current]) {
            if (distance[neighbor] == -1) { 
                distance[neighbor] = distance[current] + 1;
                q.push(neighbor);
            }
        }
    }
    
    for (int i = 1; i <= n; ++i) {
        std::cout << distance[i] << " ";
    }
    
    return 0;
}