#include <iostream> // O(n * k) O(n²)
#include <queue>
#include <string>
#include <vector>
#include <cstring>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

int main() {
    fast_io();

    int n;
    std::cin >> n;

    if (n == 1) {
        std::cout << 1 << "\n";
        return 0;
    }

    bool visited[1001][1001];
    std::memset(visited, false, sizeof(visited));

    std::queue<std::pair<std::pair<int,int>, std::string>> q;
    for (int d = 1; d <= 9; d++) {
        if (d <= n) {
            int r = d % n;
            q.push({{r, d}, std::to_string(d)});
            visited[r][d] = true;
        }
    }

    while (!q.empty()) {
        auto front = q.front();
        q.pop();
        int rem = front.first.first;
        int sum = front.first.second;
        std::string numStr = front.second;

        if (rem == 0 && sum == n) {
            std::cout << numStr << "\n";
            return 0;
        }

        for (int d = 0; d <= 9; d++) {
            int newSum = sum + d;
            if (newSum <= n) {
                int newRem = (rem * 10 + d) % n;
                if (!visited[newRem][newSum]) {
                    visited[newRem][newSum] = true;
                    q.push({{newRem, newSum}, numStr + char('0' + d)});
                }
            }
        }
    }

    return 0;
}
