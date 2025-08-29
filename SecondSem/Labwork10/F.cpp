#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>

struct Point {
    int x{}, y{};
};

struct Edge {
    int from{};
    int to{};
    long long squared_distance{};

    bool operator<(const Edge& other) const {
        return squared_distance < other.squared_distance;
    }
};

class DisjointSets {
private:
    std::vector<int> parent;

public:
    explicit DisjointSets(const int size) : parent(size) {
        for (int i = 0; i < size; ++i) {
            parent[i] = i;
        }
    }

    int findSet(const int vertex) {
        if (parent[vertex] == vertex) {
            return vertex;
        }
        return parent[vertex] = findSet(parent[vertex]);
    }

    bool unite(int first, int second) {
        first = findSet(first);
        second = findSet(second);
        
        if (first == second) {
            return false;
        }
        
        parent[second] = first;
        return true;
    }
};

class Grid {
private:
    const int width;
    const int cell_size;
    
public:
    Grid(const int max_coord, const int cell_sz) : 
        width(max_coord / cell_sz + 1),
        cell_size(cell_sz) {}

    int getBucketIndex(const int x, const int y) const {
        const int col = x / cell_size;
        const int row = y / cell_size;
        return col + row * width;
    }

    int getWidth() const { return width; }
    int getCellSize() const { return cell_size; }
};

class MinimumSpanningTree {
private:
    std::vector<Point> points;
    std::vector<Edge> edges;
    std::vector<std::pair<int, int>> mst_edges;
    double total_length{};
    
    static constexpr int NEIGHBOR_RANGE = 2;
    static constexpr double DENSITY_FACTOR = 5.0;

    int calculateCellSize(const int max_x, const int max_y) const {
        const double area = static_cast<double>(max_x + 1) * (max_y + 1);
        const double target_density = points.size() / DENSITY_FACTOR;
        return std::max(1, static_cast<int>(std::floor(std::sqrt(area / target_density))));
    }

    std::pair<int, int> findMaxCoordinates() const {
        int max_x = 0, max_y = 0;
        for (const auto& point : points) {
            max_x = std::max(max_x, point.x);
            max_y = std::max(max_y, point.y);
        }
        return {max_x, max_y};
    }

    std::vector<std::vector<int>> createBuckets(const Grid& grid) const {
        std::vector<std::vector<int>> buckets(grid.getWidth() * grid.getWidth());
        for (int i = 0; i < points.size(); ++i) {
            const int bucket = grid.getBucketIndex(points[i].x, points[i].y);
            buckets[bucket].push_back(i);
        }
        return buckets;
    }

    void generateEdges(const Grid& grid) {
        const auto buckets = createBuckets(grid);
        const int grid_size = grid.getWidth();
        edges.reserve(points.size() * 10);

        for (int row = 0; row < grid_size; ++row) {
            for (int col = 0; col < grid_size; ++col) {
                processGridCell(row, col, grid_size, buckets);
            }
        }
    }

    void processGridCell(const int row, const int col, const int grid_size, 
                        const std::vector<std::vector<int>>& buckets) {
        const int current_bucket = col + row * grid_size;
        const auto& current_points = buckets[current_bucket];
        
        if (current_points.empty()) return;

        for (int i = 0; i < current_points.size(); ++i) {
            processPointInCell(i, row, col, grid_size, current_points, buckets, current_bucket);
        }
    }

    void processPointInCell(const int point_idx, const int row, const int col, 
                          const int grid_size, const std::vector<int>& current_points,
                          const std::vector<std::vector<int>>& buckets, 
                          const int current_bucket) {
        const int point = current_points[point_idx];

        for (int dr = -NEIGHBOR_RANGE; dr <= NEIGHBOR_RANGE; ++dr) {
            for (int dc = -NEIGHBOR_RANGE; dc <= NEIGHBOR_RANGE; ++dc) {
                const int new_row = row + dr;
                const int new_col = col + dc;
                
                if (!isValidGridPosition(new_row, new_col, grid_size)) continue;
                
                const int neighbor_bucket = new_col + new_row * grid_size;
                if (neighbor_bucket < current_bucket) continue;

                processNeighborBucket(point, point_idx, neighbor_bucket, current_points,
                                    buckets[neighbor_bucket], current_bucket);
            }
        }
    }

    bool isValidGridPosition(const int row, const int col, const int size) const {
        return row >= 0 && row < size && col >= 0 && col < size;
    }

    void processNeighborBucket(const int point, const int point_idx, const int neighbor_bucket,
                              const std::vector<int>& current_points,
                              const std::vector<int>& neighbor_points, 
                              const int current_bucket) {
        if (neighbor_points.empty()) return;

        if (neighbor_bucket == current_bucket) {
            for (int j = point_idx + 1; j < current_points.size(); ++j) {
                addEdge(point, current_points[j]);
            }
        } else {
            for (const int neighbor : neighbor_points) {
                addEdge(point, neighbor);
            }
        }
    }

    void addEdge(const int from, const int to) {
        const int dx = points[from].x - points[to].x;
        const int dy = points[from].y - points[to].y;
        const long long dist_sq = static_cast<long long>(dx) * dx + 
                               static_cast<long long>(dy) * dy;
        edges.push_back({from, to, dist_sq});
    }

    void constructMST() {
        std::sort(edges.begin(), edges.end());
        DisjointSets dsu(points.size());
        mst_edges.reserve(points.size() - 1);

        for (const auto& edge : edges) {
            if (dsu.unite(edge.from, edge.to)) {
                total_length += std::sqrt(static_cast<double>(edge.squared_distance));
                mst_edges.emplace_back(edge.from + 1, edge.to + 1);
                
                if (mst_edges.size() == points.size() - 1) {
                    break;
                }
            }
        }
    }

public:
    explicit MinimumSpanningTree(const int size) {
        points.resize(size);
    }

    void readPoints() {
        for (auto& point : points) {
            std::cin >> point.x >> point.y;
        }
    }

    void solve() {
        const auto [max_x, max_y] = findMaxCoordinates();
        const int cell_size = calculateCellSize(max_x, max_y);
        
        Grid grid(std::max(max_x, max_y), cell_size);
        generateEdges(grid);
        constructMST();
    }

    void printResult() const {
        std::cout << std::fixed << std::setprecision(14) << total_length << '\n';
        for (const auto& [from, to] : mst_edges) {
            std::cout << from << ' ' << to << '\n';
        }
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    MinimumSpanningTree mst(n);
    mst.readPoints();
    mst.solve();
    mst.printResult();

    return 0;
}