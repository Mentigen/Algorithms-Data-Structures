#include <iostream> // N
#include <queue>

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

class Node {
public:
    int data;
    int height;
    int leftIndex;
    int rightIndex;
    Node* left;
    Node* right;

    Node(int d) {
        data = d;
        height = 1;
        left = nullptr;
        right = nullptr;
        leftIndex = 0;
        rightIndex = 0;
    }
};

class AVL {
private:
    Node** nodes;
    Node* root;
    int n;

    void fixHeight(Node* node) {
        if (node) {
            int leftHeight = (node->left) ? node->left->height : 0;
            int rightHeight = (node->right) ? node->right->height : 0;
            node->height = 1 + std::max(leftHeight, rightHeight);
        }
    }

    int fixAllHeight(Node* node) {
        if (node == nullptr) {
            return 0;
        }
        node->height = std::max(fixAllHeight(node->left), fixAllHeight(node->right)) + 1;
        return node->height;
    }

    Node* rotateLeft(Node* node) {
        Node* temp = node->right;
        node->right = temp->left;
        temp->left = node;
        fixHeight(node);
        fixHeight(temp);
        return temp;
    }

    Node* rotateRight(Node* node) {
        Node* temp = node->left;
        node->left = temp->right;
        temp->right = node;
        fixHeight(node);
        fixHeight(temp);
        return temp;
    }

    int getBalance(Node* node) {
        return (node->right ? node->right->height : 0) - (node->left ? node->left->height : 0);
    }

    Node* balance(Node* node) {
        fixHeight(node);
        int bal = getBalance(node);
        if (bal == 2) {
            if (getBalance(node->right) < 0) {
                node->right = rotateRight(node->right);
            }
            return rotateLeft(node);
        }
        if (bal == -2) {
            if (getBalance(node->left) > 0) {
                node->left = rotateLeft(node->left);
            }
            return rotateRight(node);
        }
        return node;
    }

    Node* addNode(int key, int index, int leftIndex, int rightIndex) {
        nodes[index] = new Node(key);
        nodes[index]->leftIndex = leftIndex;
        nodes[index]->rightIndex = rightIndex;
        return nodes[index];
    }

    Node* addKey(Node* node, int key) {
        if (!node) {
            return addNode(key, n + 1, 0, 0);
        }
        if (key < node->data) {
            node->left = addKey(node->left, key);
        } else if (key > node->data) {
            node->right = addKey(node->right, key);
        }
        return balance(node);
    }

    Node* buildTree(const Node* node) {
        if (!node) {
            return nullptr;
        }

        Node* curr = new Node(node->data);
        if (node->leftIndex > 0) { 
            curr->left = buildTree(nodes[node->leftIndex]);
        }
        if (node->rightIndex > 0) { 
            curr->right = buildTree(nodes[node->rightIndex]);
        }
        return curr;
    }

    void printTree(Node* node) {
        std::queue<Node*> q;
        q.push(node);
        int counter = 1;
        while (!q.empty()) {
            Node* temp = q.front();
            q.pop();
            int value = temp->data;
            int left = 0;
            int right = 0;
            if (temp->left) {
                q.push(temp->left);
                counter++;
                left = counter;
            }
            if (temp->right) {
                q.push(temp->right);
                counter++;
                right = counter;
            }
            std::cout << value << " " << left << " " << right << '\n';
        }
    }

public:
    AVL(int size) {
        n = size;
        nodes = new Node*[n + 1];
        root = nullptr;
    }

    void insert(int value, int leftIndex, int rightIndex, int index) {
        if (index <= n) {
            addNode(value, index, leftIndex, rightIndex);
        }
    }

    void build() {
        root = buildTree(nodes[1]);
        fixAllHeight(root);
    }

    void insertKey(int value) {
        root = addKey(root, value);
    }

    void print() {
        std::cout << n + 1 << '\n';
        printTree(root);
    }
};

int main() {
    fast_io();

    int n;
    std::cin >> n;

    AVL tree(n);

    int value, leftIndex, rightIndex;
    for (int i = 1; i <= n; i++) {
        std::cin >> value >> leftIndex >> rightIndex;
        tree.insert(value, leftIndex, rightIndex, i);
    }
    std::cin >> value;

    tree.build();
    tree.insertKey(value);

    tree.print();

    return 0;
}
