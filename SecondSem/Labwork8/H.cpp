// O(n + k)
#include <iostream>
#include <vector>
#include <stack>
#include <string>

const int MAXN = 1000000;

std::vector<int> graph[2 * MAXN];
std::vector<int> revgraph[2 * MAXN];
bool visited[2 * MAXN];
int component[2 * MAXN];
std::stack<int> st;

void add_implication(int from, int to) {
    graph[from].push_back(to);
    revgraph[to].push_back(from);
}

void dfs1(int node) {
    visited[node] = true;
    for (int next : graph[node]) {
        if (!visited[next]) {
            dfs1(next);
        }
    }
    st.push(node);
}

void dfs2(int node, int comp) {
    visited[node] = true;
    component[node] = comp;
    for (int next : revgraph[node]) {
        if (!visited[next]) {
            dfs2(next, comp);
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;

    for (int i = 0; i < k; i++) {
        std::string cond;
        std::cin >> cond;

        if (cond[0] == '!') {
            int a = std::stoi(cond.substr(1));
            add_implication(2 * a, 2 * a + 1);
        } else {
            int a = std::stoi(cond);
            std::string op;
            int b;
            std::cin >> op >> b;
            if (op == "||") {
                add_implication(a << 1 | 1, b << 1);     
                add_implication(2 * b + 1, 2 * a);     
            } else if (op == "->") {
                add_implication(2 * a, 2 * b);         
                add_implication(2 * b + 1, 2 * a + 1);
            } else if (op == "&") {
                add_implication(2 * a + 1, 2 * b);     
                add_implication(2 * b + 1, 2 * a);     
                add_implication(2 * a, 2 * b);         
                add_implication(2 * b, 2 * a);         
            } else if (op == "^") {
                add_implication(2 * a, 2 * b + 1);     
                add_implication(2 * b, 2 * a + 1);     
                add_implication(2 * a + 1, 2 * b);     
                add_implication(2 * b + 1, 2 * a);     
            }
        }
    }

    for (int i = 2; i <= 2 * n + 1; i++) {
        if (!visited[i]) {
            dfs1(i);
        }
    }

    for (int i = 2; i <= 2 * n + 1; i++) {
        visited[i] = false;
    }

    int comp_count = 0;
    while (!st.empty()) {
        int node = st.top();
        st.pop();
        if (!visited[node]) {
            comp_count++;
            dfs2(node, comp_count);
        }
    }

    bool satisfiable = true;
    for (int i = 1; i <= n; i++) {
        if (component[2 * i] == component[2 * i + 1]) {
            satisfiable = false;
            break;
        }
    }

    std::cout << (satisfiable ? "YES" : "NO") << std::endl;

    return 0;
}