#include <iostream> // O(n * log(k)) O(k)
#include <string>
#include <queue>
#include <vector>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct Node {
    long long freq;
    Node *left, *right;
    
    Node(long long f) : freq(f), left(nullptr), right(nullptr) {}
};

struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

long long getHuffmanLength(std::vector<long long>& freq) {
    std::priority_queue<Node*, std::vector<Node*>, Compare> pq;
    
    for(int i = 0; i < 26; i++) {
        if(freq[i] > 0) {
            pq.push(new Node(freq[i]));
        }
    }
    
    long long totalLength = 0;
    
    while(pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        
        Node* parent = new Node(left->freq + right->freq);
        parent->left = left;
        parent->right = right;
        
        totalLength += parent->freq;
        pq.push(parent);
    }
    
    return totalLength;
}

int main() {
    fast_io();
    
    std::string s;
    std::cin >> s;
    
    std::vector<long long> freq(26, 0);
    
    for(char c : s) {
        freq[c - 'a']++;
    }
    
    std::cout << getHuffmanLength(freq) << "\n";
    
    return 0;
}