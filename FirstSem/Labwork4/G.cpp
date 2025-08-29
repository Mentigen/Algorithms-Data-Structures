#include <iostream> // m*n n

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct Node {
    int key;
    Node *left, *right;
    Node(int key): key(key), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int key) {
    if (root == nullptr) return new Node(key);
    if (key < root->key) {
        root->left = insert(root->left, key);
    } else if (key > root->key) {
        root->right = insert(root->right, key);
    }
    return root;
}

Node* findMin(Node* root) {
    while (root->left != nullptr) root = root->left;
    return root;
}

Node* deleteNode(Node* root, int key) {
    if (root == nullptr) return nullptr;
    if (key < root->key) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->key) {
        root->right = deleteNode(root->right, key);
    } else {
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        } else {
            Node* temp = findMin(root->right);
            root->key = temp->key;
            root->right = deleteNode(root->right, temp->key);
        }
    }
    return root;
}

void inorder(Node* root, int* arr, int& idx) {
    if (root == nullptr) return;
    inorder(root->left, arr, idx);
    arr[idx++] = root->key;
    inorder(root->right, arr, idx);
}

void mergeArrays(int* arr1, int n1, int* arr2, int n2, int* res, int& nRes) {
    int i = 0, j = 0;
    nRes = 0;
    while (i < n1 && j < n2) {
        if (arr1[i] < arr2[j]) {
            res[nRes++] = arr1[i++];
        } else if (arr1[i] > arr2[j]) {
            res[nRes++] = arr2[j++];
        } else {
            res[nRes++] = arr1[i];
            i++;
            j++;
        }
    }
    while (i < n1) res[nRes++] = arr1[i++];
    while (j < n2) res[nRes++] = arr2[j++];
}

Node* buildBST(int* arr, int start, int end) {
    if (start >= end) return nullptr;
    int mid = (start + end) / 2;
    Node* root = new Node(arr[mid]);
    root->left = buildBST(arr, start, mid);
    root->right = buildBST(arr, mid + 1, end);
    return root;
}

void deleteBST(Node* root) {
    if (root == nullptr) return;
    deleteBST(root->left);
    deleteBST(root->right);
    delete root;
}

void printTasks(int* arr, int n) {
    for (int i = 0; i < n; ++i) {
        std::cout << arr[i];
        if (i != n - 1) std::cout << " ";
    }
    std::cout << "\n";
}

int main() {
    fast_io();
    
    int n;
    std::cin >> n;

    Node* nikolay = nullptr;
    Node* stepan = nullptr;

    const int MAX_M = 50000;
    int arr1[MAX_M], arr2[MAX_M], mergedArr[MAX_M];

    for (int cmdIdx = 0; cmdIdx < n; ++cmdIdx) {
        int cmd;
        std::cin >> cmd;
        if (cmd == 0) {
            int id;
            int task;
            std::cin >> id >> task;
            if (id == 0) {
                nikolay = insert(nikolay, task);
            } else if (id == 1) {
                stepan = insert(stepan, task);
            }
        } else if (cmd == 1) {
            int id;
            int task;
            std::cin >> id >> task;
            if (id == 0) {
                nikolay = deleteNode(nikolay, task);
            } else if (id == 1) {
                stepan = deleteNode(stepan, task);
            }
        } else if (cmd == 2) {
            int idx1 = 0, idx2 = 0, nRes = 0;

            inorder(nikolay, arr1, idx1);
            inorder(stepan, arr2, idx2);

            mergeArrays(arr1, idx1, arr2, idx2, mergedArr, nRes);

            deleteBST(nikolay);
            nikolay = buildBST(mergedArr, 0, nRes);

            deleteBST(stepan);
            stepan = nullptr;

            if (nRes > 0) {
                printTasks(mergedArr, nRes);
            }
        }
    }

    deleteBST(nikolay);
    deleteBST(stepan);

    return 0;
}
