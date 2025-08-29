#include <iostream> // n*m n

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
    } else if (key > root->val) {
        root->right = insert(root->right, key);
    }
    return root;
}

TreeNode* findMin(TreeNode* root) {
    while (root->left != NULL) root = root->left;
    return root;
}

TreeNode* remove(TreeNode* root, int key) {
    if (root == NULL) return root;
    if (key < root->val) {
        root->left = remove(root->left, key);
    } else if (key > root->val) {
        root->right = remove(root->right, key);
    } else {
        if (root->left == NULL) {
            TreeNode* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == NULL) {
            TreeNode* temp = root->left;
            delete root;
            return temp;
        }
        TreeNode* temp = findMin(root->right);
        root->val = temp->val;
        root->right = remove(root->right, temp->val);
    }
    return root;
}

bool search(TreeNode* root, int key) {
    if (root == NULL) return false;
    if (key == root->val) return true;
    if (key < root->val) return search(root->left, key);
    return search(root->right, key);
}

TreeNode* findMinGreater(TreeNode* root, int key) {
    TreeNode* minGreater = NULL;
    while (root != NULL) {
        if (root->val > key) {
            minGreater = root;
            root = root->left;
        } else {
            root = root->right;
        }
    }
    return minGreater;
}

TreeNode* findMaxLess(TreeNode* root, int key) {
    TreeNode* maxLess = NULL;
    while (root != NULL) {
        if (root->val < key) {
            maxLess = root;
            root = root->right;
        } else {
            root = root->left;
        }
    }
    return maxLess;
}

int main() {
    fast_io();
    TreeNode* root = NULL;
    int op, x;
    while (std::cin >> op >> x) {
        if (op == 0) {
            root = insert(root, x);
        } else if (op == 1) {
            root = remove(root, x);
        } else if (op == 2) {
            std::cout << (search(root, x) ? "true" : "false") << '\n';
        } else if (op == 3) {
            TreeNode* result = findMinGreater(root, x);
            if (result) {
                std::cout << result->val << '\n';
            } else {
                std::cout << "none" << '\n';
            }
        } else if (op == 4) {
            TreeNode* result = findMaxLess(root, x);
            if (result) {
                std::cout << result->val << '\n';
            } else {
                std::cout << "none" << '\n';
            }
        }
    }
    return 0;
}
