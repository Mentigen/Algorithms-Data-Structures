#include <iostream> // O(N) && O(n)

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct StackNode {
    int index;
    StackNode* next;
};

struct Stack {
    StackNode* topNode = nullptr;

    void push(int idx) {
        StackNode* node = new StackNode;
        node->index = idx;
        node->next = topNode;
        topNode = node;
    }

    void pop() {
        if (topNode != nullptr) {
            StackNode* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
    }

    int topIndex() {
        if (topNode != nullptr)
            return topNode->index;
        else
            return -1; 
    }

    bool isEmpty() {
        return topNode == nullptr;
    }

    void clear() {
        while (topNode != nullptr) {
            StackNode* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
    }
};

int main() {
    fast_io();

    int n;
    std::cin >> n;

    long long* heights = new long long[n];
    for(int i = 0; i < n; i++) {
        std::cin >> heights[i];
    }

    Stack stack;
    long long maxArea = 0;
    int i = 0;

    while(i < n) {
        if(stack.isEmpty() || heights[stack.topIndex()] <= heights[i]) {
            stack.push(i++);
        }
        else {
            int topIdx = stack.topIndex();
            stack.pop();
            long long height = heights[topIdx];
            long long width = stack.isEmpty() ? i : i - stack.topIndex() - 1;
            long long area = height * width;
            if(area > maxArea) {
                maxArea = area;
            }
        }
    }

    while(!stack.isEmpty()) {
        int topIdx = stack.topIndex();
        stack.pop();
        long long height = heights[topIdx];
        long long width = stack.isEmpty() ? i : i - stack.topIndex() - 1;
        long long area = height * width;
        if(area > maxArea) {
            maxArea = area;
        }
    }

    std::cout << maxArea << std::endl;

    stack.clear();
    delete[] heights;

    return 0;
}