// O(V + E + (Q))
#include <iostream>
#include <vector>
#include <stack>

void dfs(int v, std::vector<std::vector<int>>& adj, std::vector<bool>& visited, std::stack<int>& st) {
    visited[v] = true;
    for (int u : adj[v]) {
        if (!visited[u]) {
            dfs(u, adj, visited, st);
        }
    }
    st.push(v);
}

void dfs_reverse(int v, std::vector<std::vector<int>>& adj_rev, std::vector<bool>& visited, std::vector<int>& component, int comp_id) {
    visited[v] = true;
    component[v] = comp_id;
    for (int u : adj_rev[v]) {
        if (!visited[u]) {
            dfs_reverse(u, adj_rev, visited, component, comp_id);
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, q;
    std::cin >> n >> m >> q;

    std::vector<std::vector<int>> adj(n + 1);
    std::vector<std::vector<int>> adj_rev(n + 1);

    for (int i = 0; i < m; ++i) {
        int start, end;
        std::cin >> start >> end;
        adj[start].push_back(end);
        adj_rev[end].push_back(start);
    }

    std::vector<bool> visited(n + 1, false);
    std::stack<int> st;

    for (int i = 1; i <= n; ++i) {
        if (!visited[i]) {
            dfs(i, adj, visited, st);
        }
    }

    std::fill(visited.begin(), visited.end(), false);
    std::vector<int> component(n + 1);
    int comp_id = 0;

    while (!st.empty()) {
        int v = st.top();
        st.pop();
        if (!visited[v]) {
            dfs_reverse(v, adj_rev, visited, component, comp_id);
            comp_id++;
        }
    }

    for (int i = 0; i < q; ++i) {
        int a, b;
        std::cin >> a >> b;
        if (component[a] == component[b]) {
            std::cout << "YES\n";
        } else {
            std::cout << "NO\n";
        }
    }

    return 0;
}
