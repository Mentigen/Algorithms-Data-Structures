#include <iostream> // n*m n

struct TreeNode {
    int val;
    int count; // количество узлов в поддереве
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), count(1), left(NULL), right(NULL) {}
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
    root->count++;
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
    root->count--;
    return root;
}

bool search(TreeNode* root, int key) {
    while (root != NULL) {
        if (key == root->val) {
            return true;
        } else if (key < root->val) {
            root = root->left;
        } else {
            root = root->right;
        }
    }
    return false;
}

int findKthMax(TreeNode* root, int k) {
    int rightCount = (root->right != NULL) ? root->right->count : 0;
    if (k == rightCount + 1) {
        return root->val;
    } else if (k <= rightCount) {
        return findKthMax(root->right, k);
    } else {
        return findKthMax(root->left, k - rightCount - 1);
    }
}

int main() {
    int n;
    std::cin >> n;
    TreeNode* root = NULL;
    for (int i = 0; i < n; ++i) {
        int command, k;
        std::cin >> command >> k;
        if (command == 1) {
            root = insert(root, k);
        } else if (command == 0) {
            if (root == NULL || k > root->count) {
                std::cout << "none" << std::endl;
            } else {
                std::cout << findKthMax(root, k) << std::endl;
            }
        } else if (command == -1) {
            root = remove(root, k);
        }
    }
    return 0;
}
