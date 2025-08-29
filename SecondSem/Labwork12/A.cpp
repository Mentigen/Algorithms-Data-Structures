#include <iostream>
#include <vector>
#include <algorithm>

template<typename KeyType, typename ValueType>
class HashMap {
private:
    struct Entry {
        KeyType k;
        ValueType v;
    };
    
    inline size_t getHash(const KeyType& k) const {
        return k % entries.size();
    }
    
    std::vector<Entry> entries;
    std::vector<bool> occupied;
    
public:
    class Iterator {
    private:
        typename std::vector<Entry>::iterator currEntry;
        typename std::vector<Entry>::iterator endEntry;
        std::vector<bool>::iterator currOccupied;
        
    public:
        Iterator() = default;
        
        Iterator(typename std::vector<Entry>::iterator it, 
                typename std::vector<Entry>::iterator end, 
                std::vector<bool>::iterator occ) 
        : currEntry(it), endEntry(end), currOccupied(occ) {
            while(currEntry != endEntry && !(*currOccupied)) {
                ++currEntry;
                ++currOccupied;
            }
        }
        
        Entry& operator*() { return *currEntry; }
        
        Iterator& operator++() {
            ++currEntry;
            ++currOccupied;
            
            while(currEntry != endEntry && !(*currOccupied)) {
                ++currEntry;
                ++currOccupied;
            }
            
            return *this;
        }
        
        Iterator operator++(int) {
            Iterator copy = *this;
            ++(*this);
            return copy;
        }
        
        bool operator==(const Iterator& other) const { return currEntry == other.currEntry; }
        bool operator!=(const Iterator& other) const { return currEntry != other.currEntry; }
    };
    
    HashMap() : entries(50000), occupied(50000, false) {}
    
    Iterator begin() { return Iterator(entries.begin(), entries.end(), occupied.begin()); }
    Iterator end() { return Iterator(entries.end(), entries.end(), occupied.end()); }
    
    ValueType& operator[](const KeyType& k) {
        size_t idx = getHash(k);
        
        while(occupied[idx] && entries[idx].k != k) {
            idx = (idx + 1) % entries.size();
        }
        
        entries[idx].k = k;
        occupied[idx] = true;
        
        return entries[idx].v;
    }
    
    void erase(const KeyType& k) {
        size_t idx = getHash(k);
        occupied[idx] = false;
    }
};

struct Coordinate {
    int x, y;
};

int main() {
    int numPoints;
    std::cin >> numPoints;
    
    HashMap<int, int> xFreq;
    HashMap<int, int> yFreq;
    std::vector<Coordinate> coords;
    coords.reserve(numPoints);
    
    for (int i = 0; i < numPoints; ++i) {
        int x, y;
        std::cin >> x >> y;
        
        xFreq[x]++;
        yFreq[y]++;
        
        coords.push_back({x, y});
    }
    
    for (int iteration = 0; iteration < 3; ++iteration) {
        auto maxXIt = xFreq.begin();
        auto maxYIt = yFreq.begin();
        
        for (auto it = xFreq.begin(); it != xFreq.end(); ++it) {
            if ((*it).v > (*maxXIt).v) {
                maxXIt = it;
            }
        }
        
        for (auto it = yFreq.begin(); it != yFreq.end(); ++it) {
            if ((*it).v > (*maxYIt).v) {
                maxYIt = it;
            }
        }
        
        bool removeX = (*maxXIt).v >= (*maxYIt).v;
        
        if (removeX) {
            int targetX = (*maxXIt).k;
            coords.erase(
                std::remove_if(coords.begin(), coords.end(), 
                    [targetX](const Coordinate& p) { return p.x == targetX; }),
                coords.end()
            );
            xFreq.erase(targetX);
        } else {
            int targetY = (*maxYIt).k;
            coords.erase(
                std::remove_if(coords.begin(), coords.end(), 
                    [targetY](const Coordinate& p) { return p.y == targetY; }),
                coords.end()
            );
            yFreq.erase(targetY);
        }
    }
    
    std::cout << (coords.empty() ? "YES" : "NO") << std::endl;
}
