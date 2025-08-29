#include <iostream>

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct Node {
    int val;
    int count; 
    Node *left;
    Node *right;
    Node(int v) : val(v), count(1), left(nullptr), right(nullptr) {}
};

void insert(Node *&root, int val, bool &has_duplicate) {
    if (root == nullptr) {
        root = new Node(val);
        return;
    }
    Node *current = root;
    while (true) {
        if (val < current->val) {
            if (current->left == nullptr) {
                current->left = new Node(val);
                return;
            } else {
                current = current->left;
            }
        } else if (val > current->val) {
            if (current->right == nullptr) {
                current->right = new Node(val);
                return;
            } else {
                current = current->right;
            }
        } else {
            current->count += 1;
            has_duplicate = true;
            return;
        }
    }
}

int main() {
    fast_io();

    int n;
    std::cin >> n;
    Node *root = nullptr;
    bool has_duplicate = false;

    for (int i = 0; i < n; ++i) {
        int val;
        std::cin >> val;
        insert(root, val, has_duplicate);
    }

    if (n <= 1) {
        std::cout << 0 << '\n';
        return 0;
    }

    if (has_duplicate) {
        std::cout << 0 << '\n';
        return 0;
    }

    Node *stack_nodes[100005];
    int top = -1;
    Node *current = root;
    long long prev_val = -1;
    long long min_diff = 1000000000000000000LL;

    while (current != nullptr || top != -1) {
        while (current != nullptr) {
            stack_nodes[++top] = current;
            current = current->left;
        }
        current = stack_nodes[top--];

        if (current->count > 1) {
            min_diff = 0;
            break;
        }

        if (prev_val != -1) {
            long long diff = static_cast<long long>(current->val) - prev_val;
            if (diff < min_diff) {
                min_diff = diff;
                if (min_diff == 1) {
                    break;
                }
            }
        }
        prev_val = current->val;
        current = current->right;
    }

    if (min_diff == 1000000000000000000LL) {
        std::cout << 0 << '\n';
    } else {
        std::cout << min_diff << '\n';
    }

    return 0;
}
