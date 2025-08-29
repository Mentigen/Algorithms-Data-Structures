#include <iostream> // NLogN
#include <vector>
#include <algorithm>

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct PrimeData {
    long long prime;
    long long primeFact;
    long long factor;
    
    PrimeData(long long p = 2) : prime(p), primeFact(p * p), factor(1) {}
};

class PrimeHeap {
private:
    std::vector<PrimeData> data;
    bool (*compare)(const PrimeData&, const PrimeData&);

    void siftUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (compare(data[parent], data[index])) break;
            std::swap(data[parent], data[index]);
            index = parent;
        }
    }
    
    void siftDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;
    
            if (left < data.size() && compare(data[left], data[smallest])) smallest = left;
            if (right < data.size() && compare(data[right], data[smallest])) smallest = right;
            if (smallest == index) break;
    
            std::swap(data[index], data[smallest]);
            index = smallest;
        }
    }
    
    void makeHeap() {
        for (int i = data.size() / 2 - 1; i >= 0; --i) {
            siftDown(i);
        }
    }

public:
    PrimeHeap(bool (*comp)(const PrimeData&, const PrimeData&)) : compare(comp) {}
    
    PrimeHeap(PrimeData* arr, size_t size, bool (*comp)(const PrimeData&, const PrimeData&)) : compare(comp) {
        data.assign(arr, arr + size);
        makeHeap();
    }
    
    void push(const PrimeData& val) {
        data.push_back(val);
        siftUp(data.size() - 1);
    }
    
    PrimeData extractTop() {
        PrimeData result = data[0];
        std::swap(data[0], data.back());
        data.pop_back();
        if (!data.empty()) siftDown(0);
        return result;
    }
    
    const PrimeData& getTop() const { return data[0]; }
    size_t size() const { return data.size(); }
};

bool primeGreater(const PrimeData& lhs, const PrimeData& rhs) {
    return lhs.primeFact > rhs.primeFact;
}

bool primeLower(const PrimeData& lhs, const PrimeData& rhs) {
    return lhs.primeFact < rhs.primeFact;
}

void SieveOfEratosthenes(PrimeData* primes, int n) {
    long long limit = 10000000;
    std::vector<bool> prime(limit + 1, true);

    
    for (int p = 2; p * p <= limit; p++) {
        if (prime[p] == true) {
            for (int i = p * p; n && i <= limit; i += p) {
                prime[i] = false;
            }
        }
    }

    long long current_size = 0;
    for (int p = 2; p <= limit && current_size < n; ++p) {
        if (prime[p]) {
            primes[current_size] = PrimeData(p);
            ++current_size;
        }
    }
}

bool IsGreaterThanSquare(long long x, long long y) {
    return x / y > y || (x / y == y && x % y != 0);
}

int main() {
    fast_io();
    
    size_t n;
    std::cin >> n;
    
    if (n == 1) {
        std::cout << "1\n2\n";
        return 0;
    }
    
    PrimeData primes[n];
    
    SieveOfEratosthenes(primes, n);
    
    PrimeHeap primes_max_heap(primes, n, &primeGreater);
    PrimeHeap primes_min_heap(primes, n, &primeLower);
    
    std::vector<long long> answer;
    
    while (true) {
        PrimeData top = primes_min_heap.getTop();
        
        if (primes_max_heap.getTop().prime > top.primeFact) {
            long long new_factor = (top.factor + 1) * 2 - 1;
            
            for (long long f = 0; f < new_factor - top.factor; ++f) {
                top.primeFact *= top.prime;
            }
            
            for (long long k = 0; k < new_factor - top.factor; ++k) {
                answer.push_back(primes_min_heap.getTop().prime);
            }
            
            top.factor = new_factor;
            primes_min_heap.extractTop();
            primes_min_heap.push(top);
            primes_max_heap.extractTop();
        } else {
            while (primes_max_heap.size() > 0) {
                answer.push_back(primes_max_heap.extractTop().prime);
            }
            break;
        }
    }
    
    std::vector<long long> sorted;
    while (answer.size() > 0) {
        PrimeData current;
        current.prime = answer.back();
        answer.pop_back();
        sorted.push_back(current.prime);
    }
    std::sort(sorted.begin(), sorted.end());
    
    std::cout << sorted.size() << "\n";
    for (const auto& value : sorted) {
        std::cout << value << " ";
    }
    
    return 0;
}