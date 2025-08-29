#include <iostream> // n n
#include <climits>

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct Node {
    long long value;
    long long sum;
    long long max_sub_value;
    long long min_sub_value;
    Node* left;
    Node* right;
    Node* parent;

    Node(long long val, Node* p = nullptr)
        : value(val), sum(val), max_sub_value(LLONG_MIN), min_sub_value(LLONG_MAX),
          left(nullptr), right(nullptr), parent(p) {}
};

bool CalculateMaxSum(Node* root, long long& max_sum) {
    if (root == nullptr) return true;

    bool is_left_bst = CalculateMaxSum(root->left, max_sum);
    bool is_right_bst = CalculateMaxSum(root->right, max_sum);

    if (root->parent != nullptr) {
        root->parent->sum += root->sum;

        long long min_value = std::min(root->value, root->min_sub_value);
        long long max_value = std::max(root->value, root->max_sub_value);

        if (min_value < root->parent->min_sub_value)
            root->parent->min_sub_value = min_value;
        if (max_value > root->parent->max_sub_value)
            root->parent->max_sub_value = max_value;
    }

    long long left_max = (root->left != nullptr) ? std::max(root->left->max_sub_value, root->left->value) : LLONG_MIN;
    long long right_min = (root->right != nullptr) ? std::min(root->right->min_sub_value, root->right->value) : LLONG_MAX;

    if (is_left_bst && is_right_bst && root->value > left_max && root->value < right_min) {
        if (root->sum > max_sum) max_sum = root->sum;
        return true;
    }

    return false;
}

void deleteTree(Node* root) {
    if (root == nullptr) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    fast_io();

    long long value;
    long long max_sum = 0;
    char ch;

    std::cin >> value;

    Node* root = new Node(value);
    Node* current = root;

    while (std::cin >> ch) {
        if (ch == 'l') {
            std::cin >> value;
            current->left = new Node(value, current);
            current = current->left;
        } else if (ch == 'r') {
            std::cin >> value;
            current->right = new Node(value, current);
            current = current->right;
        } else if (ch == 'u') {
            current = current->parent;
        }
    }

    CalculateMaxSum(root, max_sum);

    std::cout << max_sum << '\n';

    deleteTree(root);

    return 0;
}
