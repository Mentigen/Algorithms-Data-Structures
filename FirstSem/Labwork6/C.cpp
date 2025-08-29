#include <iostream>
#include <vector>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct Order {
    long long salary;
    long long end_time;
    
    Order(long long s, long long t) : salary(s), end_time(t) {}
    
    bool operator<(const Order& other) {
        return end_time == other.end_time ? salary < other.salary : end_time < other.end_time;
    }
    
    bool operator<=(const Order& other) {
        return end_time == other.end_time ? salary <= other.salary : end_time <= other.end_time;
    }
};

class PriorityQueue {
public:
    std::vector<Order> data_;

    PriorityQueue() = default;
    
    PriorityQueue(const PriorityQueue& other)
        : data_(other.data_)
    {}
    
    void Merge(const PriorityQueue& other) {
        for (size_t i = 0; i < other.data_.size(); ++i) {
            this->Push(other.data_[i]);
        }
    }
    
    void Push(const Order& order) {
        data_.push_back(order);
        SiftUp(data_.size() - 1);
    }
    
    void SiftUp(size_t index) {
        if (index == 0) return;
        
        while (true) {
            size_t parent_index = (index - 1) / 2;
            
            if (data_[parent_index] <= data_[index]) break;
            
            std::swap(data_[parent_index], data_[index]);
            
            if (parent_index == 0) break;
            index = parent_index;
        }
    }
    
    void SiftDown(size_t index) {
        while (true) {
            size_t left = 2 * index + 1;
            size_t right = 2 * index + 2;
            size_t smallest = index;
    
            if (left < data_.size() && data_[left] < data_[smallest]) {
                smallest = left;
            }
            if (right < data_.size() && data_[right] < data_[smallest]) {
                smallest = right;
            }
    
            if (smallest == index) break;
    
            std::swap(data_[index], data_[smallest]);
            index = smallest;
        }
    }
    
    const Order& GetMin() {
        return data_[0];
    }
    
    Order ExtractMin() {
        Order temp = data_[0];
        
        std::swap(data_[0], data_[data_.size() - 1]);
        
        data_.pop_back();
        
        SiftDown(0);
        
        return temp;
    }
    
    void DecreaseKey(long long salary, long long new_time) {
        size_t index = 0;
        
        for (; index < data_.size(); ++index) {
            if (data_[index].salary == salary) break;
        }
        
        data_[index].end_time = new_time;
        SiftDown(index);
    }
    
    bool Empty() {
        return data_.size() == 0;
    }
    
    size_t GetSize() {
        return data_.size();
    }
};

int main() {
    fast_io();
    
    long long n, m;
    std::cin >> n >> m;
    
    PriorityQueue free_queue;
    PriorityQueue busy_queue;
    
    for (long long i = 0; i < n; ++i) {
        long long salary;
        std::cin >> salary;
        
        free_queue.Push(Order(salary, 0));
    }
    
    long long answer = 0;
    
    for (long long i = 0; i < m; ++i) {
        long long start, duration;
        
        std::cin >> start >> duration;
        
        if (busy_queue.Empty()) {
            Order min_order = free_queue.ExtractMin();
            min_order.end_time = start + duration;
            busy_queue.Push(min_order);
            
            answer += min_order.salary * duration;
        } else {
            while (!busy_queue.Empty() && busy_queue.GetMin().end_time <= start) {
                Order min_order = busy_queue.ExtractMin();
                min_order.end_time = 0;
                free_queue.Push(min_order);
            }
            
            if (!free_queue.Empty()) {
                Order min_order = free_queue.ExtractMin();
                min_order.end_time = start + duration;
                answer += min_order.salary * duration;
                
                busy_queue.Push(min_order);
            }
        }        
    }
    
    std::cout << answer;
    
    return 0;
}