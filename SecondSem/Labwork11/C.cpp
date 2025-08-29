#include <iostream>
#include <vector>
#include <queue>
#include <deque>
#include <algorithm>
#include <climits>
#include <cstring>

const int MAX_VERTICES_LEFT = 1001;
const int MAX_VERTICES_RIGHT = 1001;
const int INF = INT_MAX;

int leftNodesCount, rightNodesCount, edgesCount;
std::vector<int> connections[MAX_VERTICES_LEFT];      
int leftPairing[MAX_VERTICES_LEFT], rightPairing[MAX_VERTICES_RIGHT];  
int layerDepth[MAX_VERTICES_LEFT];            
bool disabledLeft[MAX_VERTICES_LEFT], disabledRight[MAX_VERTICES_RIGHT];  

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

bool findLayeredNetwork() {
    std::deque<int> vertexQueue;
    int terminationDist = INF;
    
    for (int vertex = 1; vertex <= leftNodesCount; ++vertex) {
        if (leftPairing[vertex] != -1) {
            layerDepth[vertex] = INF;
            continue;
        }
        layerDepth[vertex] = 0;
        vertexQueue.push_back(vertex);
    }
    
    while (!vertexQueue.empty() && terminationDist == INF) {
        int current = vertexQueue.front();
        vertexQueue.pop_front();
        
        for (auto target : connections[current]) {
            int matched = rightPairing[target];
            if (matched == -1) {
                terminationDist = layerDepth[current] + 1;
            } else if (layerDepth[matched] == INF) {
                layerDepth[matched] = layerDepth[current] + 1;
                vertexQueue.push_back(matched);
            }
        }
    }
    
    return terminationDist != INF;
}

bool augmentPath(int source) {
    for (auto destination : connections[source]) {
        int paired = rightPairing[destination];
        
        bool canAugment = paired == -1 || 
                          (layerDepth[paired] > layerDepth[source] && augmentPath(paired));
                          
        if (canAugment) {
            leftPairing[source] = destination;
            rightPairing[destination] = source;
            return true;
        }
    }
    
    layerDepth[source] = INF;
    return false;
}

int computeMaximumMatching() {
    int pairsCount = 0;
    std::memset(leftPairing + 1, -1, leftNodesCount * sizeof(int));
    std::memset(rightPairing + 1, -1, rightNodesCount * sizeof(int));
    
    while (findLayeredNetwork()) {
        for (int v = 1; v <= leftNodesCount; ++v) {
            if (leftPairing[v] == -1 && augmentPath(v)) {
                ++pairsCount;
            }
        }
    }
    
    return pairsCount;
}

bool canIncreaseMatching() {
    std::vector<int> distance(leftNodesCount + 1, INF);
    std::deque<int> queue;
    int limit = INF;
    
    for (int i = 1; i <= leftNodesCount; ++i) {
        if (!disabledLeft[i] && leftPairing[i] == -1) {
            distance[i] = 0;
            queue.push_back(i);
        }
    }
    
    while (!queue.empty()) {
        int node = queue.front(); 
        queue.pop_front();
        
        if (distance[node] >= limit) continue;
        
        for (auto edge : connections[node]) {
            if (disabledRight[edge]) continue;
            
            int matchedVertex = rightPairing[edge];
            if (matchedVertex == -1) {
                limit = distance[node] + 1;
            } else if (!disabledLeft[matchedVertex] && distance[matchedVertex] == INF) {
                distance[matchedVertex] = distance[node] + 1;
                queue.push_back(matchedVertex);
            }
        }
    }
    
    return limit != INF;
}

int main() {
    fast_io();
    
    if (!(std::cin >> leftNodesCount >> rightNodesCount >> edgesCount)) {
        return 0;
    }
    
    for (int i = 1; i <= leftNodesCount; ++i) {
        connections[i].clear();
    }
    
    for (int e = 0; e < edgesCount; ++e) {
        int from, to;
        std::cin >> from >> to;
        if (from >= 1 && from <= leftNodesCount && to >= 1 && to <= rightNodesCount) {
            connections[from].push_back(to);
        }
    }

    int matchingSize = computeMaximumMatching();

    std::string leftStatus(leftNodesCount, 'P');
    std::string rightStatus(rightNodesCount, 'P');
    
    for (int vertex = 1; vertex <= leftNodesCount; ++vertex) {
        if (leftPairing[vertex] == -1) {
            leftStatus[vertex-1] = 'P';
            continue;
        }
        
        int originalPair = leftPairing[vertex];
        leftPairing[vertex] = -1;
        rightPairing[originalPair] = -1;
        disabledLeft[vertex] = true;
        
        leftStatus[vertex-1] = canIncreaseMatching() ? 'P' : 'N';
        
        disabledLeft[vertex] = false;
        leftPairing[vertex] = originalPair;
        rightPairing[originalPair] = vertex;
    }
    
    for (int vertex = 1; vertex <= rightNodesCount; ++vertex) {
        if (rightPairing[vertex] == -1) {
            rightStatus[vertex-1] = 'P';
            continue;
        }
        
        int originalPair = rightPairing[vertex];
        rightPairing[vertex] = -1;
        leftPairing[originalPair] = -1;
        disabledRight[vertex] = true;
        
        rightStatus[vertex-1] = canIncreaseMatching() ? 'P' : 'N';
        
        disabledRight[vertex] = false;
        rightPairing[vertex] = originalPair;
        leftPairing[originalPair] = vertex;
    }
    
    std::cout << leftStatus << "\n" << rightStatus << "\n";
    return 0;
}
