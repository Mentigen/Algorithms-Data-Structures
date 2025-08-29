#include <iostream>
#include <vector>
#include <cstring>

const int MAXN = 100000;
std::vector<int> children[MAXN + 1]; 
int grundy[MAXN + 1];
bool visited[MAXN + 1];

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

int getMex(const std::vector<int>& vals) {
    bool used[MAXN + 5];
    int sz = static_cast<int>(vals.size());
    std::memset(used, false, (sz + 2) * sizeof(bool));
    for (int v : vals) {
        if (v <= sz) used[v] = true;
    }
    for (int i = 0; i <= sz + 1; i++) {
        if (!used[i]) return i;
    }
    return sz + 1;
}

int computeGrundy(int v) {
    if (visited[v]) return grundy[v];
    visited[v] = true;
    if (children[v].empty()) {
        grundy[v] = 0;
        return 0;
    }
    std::vector<int> childGrundy;
    childGrundy.reserve(children[v].size());
    for (int c : children[v]) {
        childGrundy.push_back(computeGrundy(c));
    }
    grundy[v] = getMex(childGrundy);
    return grundy[v];
}

int main() {
    fast_io();

    int n;
    std::cin >> n;
    std::vector<int> parent(n + 1);
    int root = -1;
    for (int i = 1; i <= n; i++) {
        std::cin >> parent[i];
        if (parent[i] == 0) root = i;
    }
    for (int i = 1; i <= n; i++) {
        if (parent[i] != 0) children[parent[i]].push_back(i);
    }
    int g = computeGrundy(root);
    if (g == 0) std::cout << "NO\n";
    else std::cout << "YES\n";
    return 0;
}
