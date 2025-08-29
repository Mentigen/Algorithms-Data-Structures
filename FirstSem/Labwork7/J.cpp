#include <iostream>
#include <string>
#include <vector>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct Pair {
    int pos;
    char next;
    Pair(int p, char n) : pos(p), next(n) {}
};

int findInDictionary(const std::vector<std::string>& dict,
                     const std::string& str) {
    for (int i = 0; i < dict.size(); i++) {
        if (dict[i] == str) return i + 1;
    }
    return 0;
}

int main() {
    fast_io();

    std::string s;
    std::cin >> s;

    std::vector<std::string> dictionary;
    std::string current = "";

    for (size_t i = 0; i < s.length();) {
        std::string temp = current + s[i];
        int pos = findInDictionary(dictionary, temp);

        if (pos != 0) {
            current = temp;
            i++;
        } else {
            dictionary.push_back(temp);
            pos = findInDictionary(dictionary, current);
            std::cout << (current.empty() ? 0 : pos) << " " << s[i] << "\n";
            current = "";
            i++;
        }
    }

    if (!current.empty()) {
        int pos = findInDictionary(dictionary, current);
        std::cout << pos << " " << "\n";
    }

    return 0;
}