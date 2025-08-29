#include <iostream>

inline void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

class Heap {
    int* arr;
    int size;
    bool isMinHeap;
    
public:
    Heap(int cap, bool isMin) : size(0), isMinHeap(isMin) {
        arr = new int[cap];
    }
    
    Heap(int* values, int count, bool isMin) : isMinHeap(isMin) {
        arr = new int[count];
        buildHeap(values, count);
    }
    
    ~Heap() {
        delete[] arr;
    }
    
    void push(int val) {
        arr[size] = val;
        heapifyUp(size++);
    }
    
    int pop() {
        int result = arr[0];
        arr[0] = arr[--size];
        heapifyDown(0);
        return result;
    }
    
    inline int top() const {
        return arr[0];
    }
    
    inline int getSize() const {
        return size;
    }
    
private:
    void heapifyUp(int index) {
        int val = arr[index];
        while (index) {
            int parent = (index - 1) >> 1;
            if (!shouldSwap(val, arr[parent])) break;
            arr[index] = arr[parent];
            index = parent;
        }
        arr[index] = val;
    }
    
    void heapifyDown(int index) {
        int val = arr[index];
        int half = size >> 1;
        
        while (index < half) {
            int child = (index << 1) + 1;
            int right = child + 1;
            
            if (right < size && shouldSwap(arr[right], arr[child])) {
                child = right;
            }
            
            if (!shouldSwap(arr[child], val)) break;
            
            arr[index] = arr[child];
            index = child;
        }
        arr[index] = val;
    }
    
    void buildHeap(int* values, int count) {
        for (int i = 0; i < count; i++) {
            arr[i] = values[i];
        }
        size = count;
        for (int i = (size / 2) - 1; i >= 0; i--) {
            heapifyDown(i);
        }
    }
    
    inline bool shouldSwap(int a, int b) {
        return isMinHeap ? a < b : a > b;
    }
};

class MedianFinder {
    Heap maxHeap;
    Heap minHeap;
    
public:
    MedianFinder(int capacity) : maxHeap(capacity, false), minHeap(capacity, true) {}
    
    MedianFinder(int* values, int count) : 
        maxHeap(values, (count + 1) / 2, false), 
        minHeap(values + (count + 1) / 2, count / 2, true) {
    }
    
    void addNum(int num) {
        if (maxHeap.getSize() == 0 || num <= maxHeap.top()) {
            maxHeap.push(num);
            if (maxHeap.getSize() > minHeap.getSize() + 1) {
                minHeap.push(maxHeap.pop());
            }
        } else {
            minHeap.push(num);
            if (minHeap.getSize() > maxHeap.getSize()) {
                maxHeap.push(minHeap.pop());
            }
        }
    }
    
    inline int findMedian() const {
        return maxHeap.getSize() > minHeap.getSize() ? 
               maxHeap.top() : 
               (maxHeap.top() + minHeap.top()) >> 1;
    }
};

int main() {
    fast_io();
    
    int n;
    std::cin >> n;
    
    MedianFinder mf(n);
    
    char output_buffer[16];
    int num;
    
    for (int i = 0; i < n; ++i) {
        std::cin >> num;
        mf.addNum(num);
        
        int median = mf.findMedian();
        int pos = 0;
        
        if (median == 0) {
            output_buffer[pos++] = '0';
        } else {
            if (median < 0) {
                output_buffer[pos++] = '-';
                median = -median;
            }
            
            char temp[16];
            int temp_pos = 0;
            
            while (median) {
                temp[temp_pos++] = '0' + (median % 10);
                median /= 10;
            }
            
            while (temp_pos > 0) {
                output_buffer[pos++] = temp[--temp_pos];
            }
        }
        
        output_buffer[pos++] = '\n';
        std::cout.write(output_buffer, pos);
    }
    
    return 0;
}