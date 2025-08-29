#include <iostream> //n^2 n

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

TreeNode* insert(TreeNode* root, int key) {
    if (root == NULL) {
        return new TreeNode(key);
    }
    if (key < root->val) {
        root->left = insert(root->left, key);
    } else {
        root->right = insert(root->right, key);
    }
    return root;
}

void traverse(TreeNode* root) {
    if (root != NULL) {
        traverse(root->left);
        std::cout << root->val << " ";
        traverse(root->right);
    }
}

int main() {
    fast_io();
    int n;
    std::cin >> n;
    int* values = new int[n];
    for (int i = 0; i < n; ++i) {
        std::cin >> values[i];
    }

    TreeNode* root = NULL;
    for (int i = 0; i < n; ++i) {
        root = insert(root, values[i]);
    }

    traverse(root);

    delete[] values;
    return 0;
}
