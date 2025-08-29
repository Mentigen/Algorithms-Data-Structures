#include <iostream> // NLog(N+M)
#include <string>
 
void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct bst {
    std::string value;
    int height;
    bst* left;
    bst* right;
    bst(std::string k) : value(k), left(nullptr), right(nullptr), height(1) {}
};

int height(bst* root) {
    return root ? root->height : 0;
}

int getBalance(bst* root) {
    return root ? height(root->right) - height(root->left) : 0;
}

bst* rotateRight(bst* root) {
    bst* node = root->left;
    bst* node2 = node->right;

    node->right = root;
    root->left = node2;

    root->height = std::max(height(root->left), height(root->right)) + 1;
    node->height = std::max(height(node->left), height(node->right)) + 1;
    return node;
}

bst* rotateLeft(bst* root) {
    bst* node = root->right;
    bst* node2 = node->left;

    node->left = root;
    root->right = node2;

    root->height = std::max(height(root->left), height(root->right)) + 1;
    node->height = std::max(height(node->left), height(node->right)) + 1;
    return node;
}

bst* bstAdd(bst* root, const std::string& value, bool& used) {
    if (root == nullptr) {
        return new bst(value);
    }

    if (value == root->value) {
        used = true;
        return root;
    }

    if (value < root->value) {
        root->left = bstAdd(root->left, value, used);
    } else {
        root->right = bstAdd(root->right, value, used);
    }

    root->height = std::max(height(root->left), height(root->right)) + 1;

    int balance = getBalance(root);

    if (balance < -1) {
        if (value < root->left->value) {
            return rotateRight(root);
        } else {
            root->left = rotateLeft(root->left);
            return rotateRight(root);
        }
    }
    if (balance > 1) {
        if (value > root->right->value) {
            return rotateLeft(root);
        } else {
            root->right = rotateRight(root->right);
            return rotateLeft(root);
        }
    }

    return root;
}

int main() {
    fast_io();

    int n;
    std::cin >> n;

    std::string word;
    std::cin >> word;
    bst* root = new bst(word);
    --n;

    int M = 0;

    while (n--) {
        std::cin >> word;

        bool used = false; 
        root = bstAdd(root, word, used);

        if (used) {
            bool letters[256] = {false};  
            int count = 0;

            for (char ch : word) {
                if (!letters[ch]) {
                    letters[ch] = true;
                    ++count;
                }
            }
            M += count;
        }
    }

    std::cout << M;
    return 0;
}
