#include <iostream>
#include <vector>
#include <cstdlib>

const int HASH_TABLE_SIZE = 4096;
const int MAX_LETTERS = 100000;

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

class SubstringMatcher {
private:
    struct HashEntry {
        long long hash1;
        long long hash2;
        bool occupied;
        
        HashEntry() : hash1(0), hash2(0), occupied(false) {}
    };
    
    std::vector<HashEntry> hashTable;
    std::vector<long long> randomVals1;
    std::vector<long long> randomVals2;
    
    int getHashIndex(long long key1, long long key2) {
        long long combined = key1;
        combined ^= key2 + 0x9e3779b97f4a7c15ULL + (combined << 6) + (combined >> 2);
        return static_cast<int>(combined % HASH_TABLE_SIZE);
    }
    
public:
    SubstringMatcher() : hashTable(HASH_TABLE_SIZE), 
                         randomVals1(MAX_LETTERS + 1),
                         randomVals2(MAX_LETTERS + 1) {
        std::srand(12345);
        
        for (int i = 1; i <= MAX_LETTERS; ++i) {
            long long a = static_cast<long long>(std::rand());
            long long b = static_cast<long long>(std::rand());
            randomVals1[i] = (a << 32) | b;
            
            a = static_cast<long long>(std::rand());
            b = static_cast<long long>(std::rand());
            randomVals2[i] = (a << 32) | b;
        }
    }
    
    void clearTable() {
        for (auto& entry : hashTable) {
            entry.occupied = false;
        }
    }
    
    void insert(long long key1, long long key2) {
        int idx = getHashIndex(key1, key2);
        
        while (hashTable[idx].occupied) {
            if (hashTable[idx].hash1 == key1 && hashTable[idx].hash2 == key2) {
                return;
            }
            idx = (idx + 1) % HASH_TABLE_SIZE;
        }
        
        hashTable[idx].occupied = true;
        hashTable[idx].hash1 = key1;
        hashTable[idx].hash2 = key2;
    }
    
    bool contains(long long key1, long long key2) {
        int idx = getHashIndex(key1, key2);
        
        while (hashTable[idx].occupied) {
            if (hashTable[idx].hash1 == key1 && hashTable[idx].hash2 == key2) {
                return true;
            }
            idx = (idx + 1) % HASH_TABLE_SIZE;
        }
        
        return false;
    }
    
    void buildFromSequence(const std::vector<int>& sequence, int length, int windowSize) {
        long long hash1 = 0, hash2 = 0;
        
        for (int i = 0; i < windowSize; ++i) {
            hash1 += randomVals1[sequence[i]];
            hash2 += randomVals2[sequence[i]];
        }
        insert(hash1, hash2);
        
        for (int i = 1; i <= length - windowSize; ++i) {
            hash1 = hash1 - randomVals1[sequence[i-1]] + randomVals1[sequence[i+windowSize-1]];
            hash2 = hash2 - randomVals2[sequence[i-1]] + randomVals2[sequence[i+windowSize-1]];
            insert(hash1, hash2);
        }
    }
    
    bool hasMatchingSubstring(const std::vector<int>& sequence, int length, int windowSize) {
        long long hash1 = 0, hash2 = 0;
        
        for (int i = 0; i < windowSize; ++i) {
            hash1 += randomVals1[sequence[i]];
            hash2 += randomVals2[sequence[i]];
        }
        if (contains(hash1, hash2)) {
            return true;
        }
        
        for (int i = 1; i <= length - windowSize; ++i) {
            hash1 = hash1 - randomVals1[sequence[i-1]] + randomVals1[sequence[i+windowSize-1]];
            hash2 = hash2 - randomVals2[sequence[i-1]] + randomVals2[sequence[i+windowSize-1]];
            if (contains(hash1, hash2)) {
                return true;
            }
        }
        
        return false;
    }
    
    int findLongestCommonSubstring(const std::vector<int>& seq1, int len1, 
                                  const std::vector<int>& seq2, int len2) {
        int maxPossibleLength = std::min(len1, len2);
        
        for (int substringLen = maxPossibleLength; substringLen >= 1; --substringLen) {
            clearTable();
            buildFromSequence(seq1, len1, substringLen);
            if (hasMatchingSubstring(seq2, len2, substringLen)) {
                return substringLen;
            }
        }
        
        return 0;
    }
};

int main() {
    fast_io();
    
    int firstLength, secondLength;
    std::cin >> firstLength;
    
    std::vector<int> firstSequence(firstLength);
    for (int i = 0; i < firstLength; ++i) {
        std::cin >> firstSequence[i];
    }
    
    std::cin >> secondLength;
    std::vector<int> secondSequence(secondLength);
    for (int i = 0; i < secondLength; ++i) {
        std::cin >> secondSequence[i];
    }
    
    SubstringMatcher matcher;
    int result = matcher.findLongestCommonSubstring(
        firstSequence, firstLength, 
        secondSequence, secondLength
    );
    
    std::cout << result;
    
    return 0;
}
