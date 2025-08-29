// O(N³)
#include <iostream>
#include <vector>
#include <queue>
#include <climits>

class Grid3D {
    struct Point {
        int x, y, z;
        Point(int x_ = 0, int y_ = 0, int z_ = 0) : x(x_), y(y_), z(z_) {}
        bool operator==(const Point& other) const {
            return x == other.x && y == other.y && z == other.z;
        }
    };

    int N = 102;
    std::vector<std::vector<std::vector<bool>>> blocked;
    std::vector<std::vector<std::vector<int>>> dist;

public:
    Grid3D() : blocked(N, std::vector<std::vector<bool>>(N, std::vector<bool>(N))),
               dist(N, std::vector<std::vector<int>>(N, std::vector<int>(N))) {}

    void blockColumn(int x, int y, int fromZ, int height) {
        for (int z = fromZ; z < std::min(fromZ + height, N); ++z) {
            blocked[x][y][z] = true;
        }
    }

    int findPath(const Point& start, const Point& end) {
        if (start == end) return 0;
        if (blocked[start.x][start.y][start.z] || blocked[end.x][end.y][end.z]) return -1;

        for (auto& layer : dist)
            for (auto& row : layer)
                std::fill(row.begin(), row.end(), INT_MAX);

        const int dx[] = {-1, 1, 0, 0, 0, 0};
        const int dy[] = {0, 0, -1, 1, 0, 0};
        const int dz[] = {0, 0, 0, 0, -1, 1};

        std::queue<Point> q;
        q.push(start);
        dist[start.x][start.y][start.z] = 0;

        while (!q.empty()) {
            Point cur = q.front();
            q.pop();

            for (int i = 0; i < 6; ++i) {
                Point next(cur.x + dx[i], cur.y + dy[i], cur.z + dz[i]);

                if (next.x < 0 || next.x >= N || next.y < 0 || next.y >= N || 
                    next.z < 0 || next.z >= N || blocked[next.x][next.y][next.z])
                    continue;

                int newDist = dist[cur.x][cur.y][cur.z] + 1;
                if (newDist < dist[next.x][next.y][next.z]) {
                    dist[next.x][next.y][next.z] = newDist;
                    if (next == end) return newDist;
                    q.push(next);
                }
            }
        }
        return -1;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int k, e;
    std::cin >> k >> e;

    int sx, sy, sz, ex, ey, ez;
    std::cin >> sx >> sy >> sz >> ex >> ey >> ez;

    Grid3D grid;
    while (k--) {
        int x, y, z, h;
        std::cin >> x >> y >> z >> h;
        grid.blockColumn(x, y, z, h);
    }

    std::cout << grid.findPath({sx, sy, sz}, {ex, ey, ez}) << '\n';
    return 0;
}
