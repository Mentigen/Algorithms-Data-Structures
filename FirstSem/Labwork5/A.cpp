#include <iostream> // N N

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct Node {
    long long key;
    int left;
    int right;
};

const int MAXN = 200005;
Node nodes[MAXN];
int parent_arr[MAXN] = {0};
int height_arr[MAXN] = {0};

int main() {
    fast_io();

    int n;
    std::cin >> n;

    for (int i = 1; i <= n; i++) {
        std::cin >> nodes[i].key >> nodes[i].left >> nodes[i].right;
        if (nodes[i].left != 0) parent_arr[nodes[i].left] = i;
        if (nodes[i].right != 0) parent_arr[nodes[i].right] = i;
    }

    int root = 0;
    for (int i = 1; i <= n; i++) {
        if (parent_arr[i] == 0) {
            root = i;
            break;
        }
    }

    int stack_nodes[2 * MAXN];
    bool stack_processed[2 * MAXN];
    int stack_size = 0;
    stack_nodes[stack_size] = root;
    stack_processed[stack_size] = false;
    stack_size++;

    while (stack_size > 0) {
        int node = stack_nodes[stack_size - 1];
        bool processed = stack_processed[stack_size - 1];
        if (!processed) {
            stack_processed[stack_size - 1] = true;
            if (nodes[node].right != 0) {
                stack_nodes[stack_size] = nodes[node].right;
                stack_processed[stack_size] = false;
                stack_size++;
            }
            if (nodes[node].left != 0) {
                stack_nodes[stack_size] = nodes[node].left;
                stack_processed[stack_size] = false;
                stack_size++;
            }
        } else {
            stack_size--;
            int left = nodes[node].left;
            int right = nodes[node].right;
            int left_h = left != 0 ? height_arr[left] : 0;
            int right_h = right != 0 ? height_arr[right] : 0;
            height_arr[node] = std::max(left_h, right_h) + 1;
        }
    }

    for (int i = 1; i <= n; i++) {
        int left = nodes[i].left;
        int right = nodes[i].right;
        int left_h = left != 0 ? height_arr[left] : 0;
        int right_h = right != 0 ? height_arr[right] : 0;
        int balance = right_h - left_h;
        std::cout << balance << "\n";
    }

    return 0;
}