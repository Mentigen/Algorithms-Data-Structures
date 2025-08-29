#include <iostream>
#include <vector>

inline void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

class PriorityQueue {
private:
    std::vector<int> arr;
    int size;

    void siftDown(int index) {
        int left = 2 * index + 1;
        int right = left + 1;
        int smallest = index;

        if (left < size && arr[left] < arr[smallest]) {
            smallest = left;
        }
        if (right < size && arr[right] < arr[smallest]) {
            smallest = right;
        }

        if (smallest != index) {
            std::swap(arr[index], arr[smallest]);
            siftDown(smallest);
        }
    }

    void siftUp(int index) {
        if (index <= 0 || index >= size) return;
        
        int parent = (index - 1) / 2;
        if (arr[parent] > arr[index]) {
            std::swap(arr[parent], arr[index]);
            siftUp(parent);
        }
    }

public:
    PriorityQueue() : size(0) {}

    int extractMin() {
        if (size == 0) {
            return -1;
        }
        
        int min = arr[0];
        arr[0] = arr[--size];
        arr.pop_back();
        
        if (size > 0) {
            siftDown(0);
        }
        
        return min;
    }

    void insert(int value) {
        arr.push_back(value);
        siftUp(size++);
    }

    void decrease(int oldValue, int newValue) {
        for (int i = 0; i < size; ++i) {
            if (arr[i] == oldValue) {
                arr[i] = newValue;
                siftUp(i);
                return;
            }
        }
    }

    void merge(const PriorityQueue& other) {
        if (this == &other || other.size == 0) {
            return;
        }
        
        for (int i = 0; i < other.size; ++i) {
            insert(other.arr[i]);
        }
    }
};

int main() {
    fast_io();

    std::vector<PriorityQueue> queues;
    std::string command;

    while (std::cin >> command) {
        if (command == "create") {
            queues.push_back(PriorityQueue());
        }
        else if (command == "insert") {
            int index, value;
            std::cin >> index >> value;
            queues[index].insert(value);
        }
        else if (command == "extract-min") {
            int index;
            std::cin >> index;
            int result = queues[index].extractMin();
            std::cout << (result == -1 ? "*" : std::to_string(result)) << '\n';
        }
        else if (command == "merge") {
            int index1, index2;
            std::cin >> index1 >> index2;
            queues.push_back(queues[index1]);
            queues.back().merge(queues[index2]);
        }
        else if (command == "decrease-key") {
            int index, oldValue, newValue;
            std::cin >> index >> oldValue >> newValue;
            queues[index].decrease(oldValue, newValue);
        }
    }
    
    return 0;
}
