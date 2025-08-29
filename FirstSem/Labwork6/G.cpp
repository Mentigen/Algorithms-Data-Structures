#include <iostream>
#include <vector>

class FibonacciHeap {
private:
    struct Node {
        int key;
        int degree;
        bool marked;
        Node* parent;
        Node* child;
        Node* left;
        Node* right;
        
        Node(int k) : key(k), degree(0), marked(false), 
                     parent(nullptr), child(nullptr) {
            left = right = this;
        }
    };

    Node* min;
    int size;

    void link(Node* y, Node* x) {
        y->left->right = y->right;
        y->right->left = y->left;
        y->parent = x;
        if (!x->child) {
            x->child = y;
            y->right = y;
            y->left = y;
        } else {
            y->left = x->child;
            y->right = x->child->right;
            x->child->right = y;
            y->right->left = y;
        }
        x->degree++;
        y->marked = false;
    }

    void consolidate() {
        if (!min) return;
        
        std::vector<Node*> degree_table(32, nullptr); // 2^32 достаточно для int

        Node* w = min;
        Node* next;
        do {
            next = w->right;
            Node* x = w;
            int d = x->degree;
            while (degree_table[d]) {
                Node* y = degree_table[d];
                if (x->key > y->key) {
                    std::swap(x, y);
                }
                link(y, x);
                degree_table[d] = nullptr;
                d++;
            }
            degree_table[d] = x;
            w = next;
        } while (w != min);

        min = nullptr;
        for (Node* n : degree_table) {
            if (n) {
                if (!min) {
                    min = n;
                    n->left = n->right = n;
                } else {
                    n->left = min;
                    n->right = min->right;
                    min->right->left = n;
                    min->right = n;
                    if (n->key < min->key) {
                        min = n;
                    }
                }
            }
        }
    }

public:
    FibonacciHeap() : min(nullptr), size(0) {}

    void insert(int key) {
        Node* node = new Node(key);
        if (!min) {
            min = node;
        } else {
            node->left = min;
            node->right = min->right;
            min->right->left = node;
            min->right = node;
            if (key < min->key) {
                min = node;
            }
        }
        size++;
    }

    int extract_min() {
        if (!min) return -1;

        Node* z = min;
        int result = z->key;

        if (z->child) {
            Node* child = z->child;
            Node* end = child;
            do {
                Node* next = child->right;
                child->parent = nullptr;
                child->left = min;
                child->right = min->right;
                min->right->left = child;
                min->right = child;
                child = next;
            } while (child != end);
        }

        z->left->right = z->right;
        z->right->left = z->left;

        if (z == z->right) {
            min = nullptr;
        } else {
            min = z->right;
            consolidate();
        }

        delete z;
        size--;
        return result;
    }

    void decrease_key(int old_key, int new_key) {
        if (!min) return;
        
        Node* target = nullptr;
        Node* curr = min;
        do {
            if (curr->key == old_key) {
                target = curr;
                break;
            }
            curr = curr->right;
        } while (curr != min);

        if (target) {
            target->key = new_key;
            Node* parent = target->parent;
            if (parent && target->key < parent->key) {
                target->left->right = target->right;
                target->right->left = target->left;
                if (parent->child == target) {
                    if (target->right == target) {
                        parent->child = nullptr;
                    } else {
                        parent->child = target->right;
                    }
                }
                target->parent = nullptr;
                target->left = min;
                target->right = min->right;
                min->right->left = target;
                min->right = target;
            }
            if (target->key < min->key) {
                min = target;
            }
        }
    }

    std::vector<int> get_values() const {
        std::vector<int> values;
        if (!min) return values;
        
        Node* curr = min;
        do {
            values.push_back(curr->key);
            curr = curr->right;
        } while (curr != min);
        
        return values;
    }
};

class HeapManager {
private:
    std::vector<FibonacciHeap*> heaps;

public:
    void create() {
        heaps.push_back(new FibonacciHeap());
    }

    void insert(int heap_idx, int value) {
        if (heap_idx >= 0 && heap_idx < heaps.size()) {
            heaps[heap_idx]->insert(value);
        }
    }

    void merge(int heap1_idx, int heap2_idx) {
        if (heap1_idx >= 0 && heap1_idx < heaps.size() &&
            heap2_idx >= 0 && heap2_idx < heaps.size()) {
            
            FibonacciHeap* new_heap = new FibonacciHeap();
            std::vector<int> values1 = heaps[heap1_idx]->get_values();
            std::vector<int> values2 = heaps[heap2_idx]->get_values();
            
            for (int val : values1) {
                new_heap->insert(val);
            }
            for (int val : values2) {
                new_heap->insert(val);
            }
            
            heaps.push_back(new_heap);
        }
    }

    void decrease_key(int heap_idx, int old_key, int new_key) {
        if (heap_idx >= 0 && heap_idx < heaps.size()) {
            heaps[heap_idx]->decrease_key(old_key, new_key);
        }
    }

    int extract_min(int heap_idx) {
        if (heap_idx >= 0 && heap_idx < heaps.size()) {
            return heaps[heap_idx]->extract_min();
        }
        return -1;
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    HeapManager manager;
    std::string operation;

    while (std::cin >> operation) {
        if (operation == "create") {
            manager.create();
        }
        else if (operation == "insert") {
            int k, x;
            std::cin >> k >> x;
            manager.insert(k, x);
        }
        else if (operation == "extract-min") {
            int k;
            std::cin >> k;
            int result = manager.extract_min(k);
            if (result == -1) {
                std::cout << "*\n";
            } else {
                std::cout << result << "\n";
            }
        }
        else if (operation == "merge") {
            int k, m;
            std::cin >> k >> m;
            manager.merge(k, m);
        }
        else if (operation == "decrease-key") {
            int k, x, y;
            std::cin >> k >> x >> y;
            manager.decrease_key(k, x, y);
        }
    }
    return 0;
}