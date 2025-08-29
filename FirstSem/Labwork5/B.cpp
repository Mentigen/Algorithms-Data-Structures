#include <iostream> // N N
#include <queue>

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct Node {
    int key;
    int left_id;
    int right_id;
    Node* left;
    Node* right;
    int height;
    int Balancing;
};

int Balancing(Node* root) {
    if (!root) return 0;
    int left_height = Balancing(root->left);
    int right_height = Balancing(root->right);
    root->height = std::max(left_height, right_height) + 1;
    root->Balancing = right_height - left_height;
    return root->height;
}

Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    Balancing(y);
    Balancing(x);
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    Balancing(x);
    Balancing(y);
    return y;
}

Node* bigRotateLeft(Node* root) {
    root->right = rotateRight(root->right);
    return rotateLeft(root);
}

Node* Build(Node* tree, int index) {
    if (index == 0) return nullptr;
    Node* node = &tree[index - 1];
    node->left = Build(tree, node->left_id);
    node->right = Build(tree, node->right_id);
    return node;
}

Node* treeRotation(Node* root) {
    Balancing(root);
    if (root->Balancing != 2) {
        return root;
    }
    if (root->right->Balancing < 0) {
        return bigRotateLeft(root);
    } else {
        return rotateLeft(root);
    }
}

void print(Node* root) {
    std::queue<Node*> tree;
    tree.push(root);
    int counter = 1;
    while (!tree.empty()) {
        Node* tmp = tree.front();
        tree.pop();
        int index_left = 0;
        int index_right = 0;
        if (tmp->left != nullptr) {
            tree.push(tmp->left);
            ++counter;
            index_left = counter;
        }
        if (tmp->right != nullptr) {
            tree.push(tmp->right);
            ++counter;
            index_right = counter;
        }
        std::cout << tmp->key << ' ' << index_left << ' ' << index_right << '\n';
    }
}

int main() {
    fast_io();

    int n;
    std::cin >> n;
    Node* tree = new Node[n];

    for (int i = 0; i < n; ++i) {
        int key, left, right;
        std::cin >> key >> left >> right;
        tree[i].key = key;
        tree[i].left_id = left;
        tree[i].right_id = right;
        tree[i].left = nullptr;
        tree[i].right = nullptr;
    }

    Node* root = Build(tree, 1);

    root = treeRotation(root);

    Node* outputTree[1000];
    int outputSize = 0;

    std::cout << n << '\n';
    print(root);

    free(tree);
    return 0;
}