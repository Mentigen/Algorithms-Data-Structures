#include <iostream> // n^2 n
#include <vector>

struct TreeNode {
    int value;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int val) : value(val), left(nullptr), right(nullptr) {}
};

class BinarySearchTree {
public:
    TreeNode* root;

    BinarySearchTree() : root(nullptr) {}

    void insert(int value) {
        root = insertRecursively(root, value);
    }

private:
    TreeNode* insertRecursively(TreeNode* node, int value) {
        if (node == nullptr) {
            return new TreeNode(value);
        }
        
        if (value < node->value) {
            node->left = insertRecursively(node->left, value);
        } else if (value > node->value) {
            node->right = insertRecursively(node->right, value);
        }
        return node;
    }

public:
    int getMaxDepth(TreeNode* node) {
        if (node == nullptr) return -1;
        int leftDepth = getMaxDepth(node->left);
        int rightDepth = getMaxDepth(node->right);
        return (leftDepth > rightDepth ? leftDepth : rightDepth) + 1;
    }

void rightmostValues(TreeNode* node, int level, int* result, int& maxLevel) {
    if (node == nullptr) return;

    if (level > maxLevel) {
        maxLevel = level;
    }

    result[level] = std::max(result[level], node->value);

    rightmostValues(node->right, level + 1, result, maxLevel);
    rightmostValues(node->left, level + 1, result, maxLevel);
}

void findRightmostValues() {
    int maxDepth = getMaxDepth(root);
    int* result = new int[maxDepth + 1];
    int maxLevel = -1;

    for (int i = 0; i <= maxDepth; i++) {
        result[i] = INT_MIN;  
    }

    rightmostValues(root, 0, result, maxLevel);

    for (int i = 0; i <= maxLevel; i++) {
        std::cout << result[i];
        if (i < maxLevel) {
            std::cout << " ";
        }
    }
    std::cout << std::endl;

    delete[] result;
}
};

int main() {
    int n;
    std::cin >> n;
    BinarySearchTree bst;

    for (int i = 0; i < n; i++) {
        int length;
        std::cin >> length;
        bst.insert(length);
    }

    bst.findRightmostValues();

    return 0;
}