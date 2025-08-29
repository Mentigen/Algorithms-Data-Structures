#include <iostream> // O(N) && O(N)

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct Node {
    int value;
    Node *next;
};

int main() {
    fast_io();

    int n;
    std::cin >> n;

    Node *head = nullptr;
    Node *tail = nullptr;

    for (int i = 0; i < n; ++i) {
        char sign;
        std::cin >> sign;
        if (sign == '+') {
            int x;
            std::cin >> x;
            Node *newNode = new Node;
            newNode -> value = x;
            newNode -> next = nullptr;

            if (tail != nullptr) {
                tail -> next = newNode;
            }
            tail = newNode;

            if (head == nullptr) {
                head = newNode;
            }
        } else if (sign == '-') {
            if (head != nullptr) {
                std::cout << head -> value << '\n';
                head = head -> next;
            }
        }
    }

    return 0;
}
