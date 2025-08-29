#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <algorithm>

const double PI = acos(-1.0);
const double EPS = 1e-9;

struct Point {
    int x, y;
    Point(int _x = 0, int _y = 0) : x(_x), y(_y) {}
};

struct Edge {
    int to;
    int id;
    double angle;
    bool used;
    
    Edge(int _to, int _id, double _angle) : to(_to), id(_id), angle(_angle), used(false) {}
};

double normalizeAngle(double angle) {
    while (angle < 0) angle += 2 * PI;
    while (angle >= 2 * PI) angle -= 2 * PI;
    return angle;
}

double angleBetween(double angle1, double angle2) {
    angle1 = normalizeAngle(angle1);
    angle2 = normalizeAngle(angle2);
    
    double diff = fabs(angle1 - angle2);
    if (diff > PI) diff = 2 * PI - diff;
    
    return diff;
}

void findEulerianCycle(int v, std::vector<std::vector<Edge>>& graph, std::vector<int>& path) {
    for (int i = 0; i < graph[v].size(); ++i) {
        Edge& e = graph[v][i];
        if (!e.used) {
            e.used = true;
            
            for (Edge& back_e : graph[e.to]) {
                if (back_e.to == v && back_e.id == e.id && !back_e.used) {
                    back_e.used = true;
                    break;
                }
            }
            
            findEulerianCycle(e.to, graph, path);
        }
    }
    
    path.push_back(v);
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    int n, m;
    std::cin >> n >> m;
    
    std::vector<Point> nodes(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> nodes[i].x >> nodes[i].y;
    }
    
    std::vector<std::vector<Edge>> graph(n);
    
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        
        double angle = atan2(nodes[v].y - nodes[u].y, nodes[v].x - nodes[u].x);
        graph[u].push_back(Edge(v, i, angle));
        graph[v].push_back(Edge(u, i, angle + PI));
    }
    
    std::vector<int> eulerianPath;
    findEulerianCycle(0, graph, eulerianPath);
    std::reverse(eulerianPath.begin(), eulerianPath.end());
    
    double totalTurn = 0;
    
    for (int i = 1; i < eulerianPath.size() - 1; ++i) {
        int prev = eulerianPath[i-1];
        int curr = eulerianPath[i];
        int next = eulerianPath[i+1];
        
        double angle1 = atan2(nodes[curr].y - nodes[prev].y, nodes[curr].x - nodes[prev].x);
        double angle2 = atan2(nodes[next].y - nodes[curr].y, nodes[next].x - nodes[curr].x);
        
        double turn = angleBetween(angle1, angle2);
        totalTurn += turn;
    }
    
    if (eulerianPath.size() > 2) {
        int prev = eulerianPath[eulerianPath.size() - 2];
        int curr = eulerianPath[eulerianPath.size() - 1];
        int next = eulerianPath[1];
        
        double angle1 = atan2(nodes[curr].y - nodes[prev].y, nodes[curr].x - nodes[prev].x);
        double angle2 = atan2(nodes[next].y - nodes[curr].y, nodes[next].x - nodes[curr].x);
        
        double turn = angleBetween(angle1, angle2);
        totalTurn += turn;
    }
    
    std::cout << std::fixed << std::setprecision(6) << totalTurn << std::endl;
    
    return 0;
}
