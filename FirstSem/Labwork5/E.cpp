#include <iostream> // NLogN
#include <cstring>

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct Node {
    Node(std::string val) : value(val) {}

    Node* left = nullptr;
    Node* right = nullptr;

    std::string value;
    int height = 1;
    int count = 1;
};

int GetMaxHeight(Node* lhs, Node* rhs) {
    if (!lhs) return rhs ? rhs->height : 0;
    if (!rhs) return lhs->height;
    return std::max(lhs->height, rhs->height);
}

class AVL {
public:
    Node* Add(std::string value);
    Node* Add(Node*& node, std::string value);

    Node* Find(std::string value);
    Node* Find(Node* node, std::string value);

    Node* Remove(std::string value);
    Node* Balance(Node* node);
    
    Node* RotateLeftSmall(Node* node);
    Node* RotateLeftBig(Node* node);
    
    Node* RotateRightSmall(Node* node);
    Node* RotateRightBig(Node* node);

    Node* root = nullptr;
};

Node* AVL::Add(std::string value) {
    return root = Add(root, value);
}

Node* AVL::Find(std::string value) {
    return Find(root, value);
}

Node* AVL::Find(Node* node, std::string value) {
    if (!node || node->value == value) return node;
    return value < node->value ? Find(node->left, value) : Find(node->right, value);
}

Node* AVL::Add(Node*& node, std::string value) {
    if (!node) return new Node(value);

    if (value < node->value) {
        node->left = Add(node->left, value);
    } else if (value > node->value) {
        node->right = Add(node->right, value);
    } else {
        node->count++;
        return node;
    }

    return Balance(node);
}

int GetBalanceFactor(Node* node) {
    int leftHeight = node->left ? node->left->height : 0;
    int rightHeight = node->right ? node->right->height : 0;
    return leftHeight - rightHeight;
}

Node* AVL::Balance(Node* node) {
    node->height = GetMaxHeight(node->left, node->right) + 1;

    int balanceFactor = GetBalanceFactor(node);

    if (balanceFactor == 2) {
        if (GetBalanceFactor(node->left) == -1) return RotateRightBig(node);
        return RotateRightSmall(node);
    } else if (balanceFactor == -2) {
        if (GetBalanceFactor(node->right) == 1) return RotateLeftBig(node);
        return RotateLeftSmall(node);
    }

    return node;
}

Node* AVL::RotateLeftSmall(Node* node) {
    Node* right = node->right;
    node->right = right->left;
    right->left = node;

    node->height = GetMaxHeight(node->left, node->right) + 1;
    right->height = GetMaxHeight(right->left, right->right) + 1;

    return right;
}

Node* AVL::RotateRightSmall(Node* node) {
    Node* left = node->left;
    node->left = left->right;
    left->right = node;

    node->height = GetMaxHeight(node->left, node->right) + 1;
    left->height = GetMaxHeight(left->left, left->right) + 1;

    return left;
}

Node* AVL::RotateLeftBig(Node* node) {
    node->right = RotateRightSmall(node->right);
    return RotateLeftSmall(node);
}

Node* AVL::RotateRightBig(Node* node) {
    node->left = RotateLeftSmall(node->left);
    return RotateRightSmall(node);
}

int main() {
    fast_io();

    AVL tree;
    int n;

    std::cin >> n;

    std::string first_s[n];
    std::string second_s[n];
    std::string third_s[n];

    for (int i = 0; i < n; ++i) {
        std::cin >> first_s[i];
        tree.Add(first_s[i]);
    }

    for (int i = 0; i < n; ++i) {
        std::cin >> second_s[i];
        tree.Add(second_s[i]);
    }

    for (int i = 0; i < n; ++i) {
        std::cin >> third_s[i];
        tree.Add(third_s[i]);
    }

    int grade[3] = {0, 0, 0};

    for (int i = 0; i < n; ++i) {
        Node* node = tree.Find(first_s[i]);
        if (node->count == 1) grade[0] += 3;
        else if (node->count == 2) grade[0] += 1;
    }

    for (int i = 0; i < n; ++i) {
        Node* node = tree.Find(second_s[i]);
        if (node->count == 1) grade[1] += 3;
        else if (node->count == 2) grade[1] += 1;
    }

    for (int i = 0; i < n; ++i) {
        Node* node = tree.Find(third_s[i]);
        if (node->count == 1) grade[2] += 3;
        else if (node->count == 2) grade[2] += 1;
    }

    std::cout << grade[0] << ' ' << grade[1] << ' ' << grade[2];

    return 0;
}
