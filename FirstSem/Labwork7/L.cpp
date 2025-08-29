#include <iostream> // O(m²) O(m)
#include <string>
#include <vector>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

bool isPowerOfTwo(int n) { return n && (!(n & (n - 1))); }

std::string decodeHamming(const std::string& encoded) {
    int n = encoded.length();
    std::string decoded;
    int error_pos = 0;

    for (int i = 1; i <= n; i++) {
        if (isPowerOfTwo(i)) {
            int parity = 0;
            for (int j = i; j <= n; j++) {
                if (j & i) {
                    parity ^= (encoded[j - 1] - '0');
                }
            }
            if (parity != 0) error_pos += i;
        }
    }

    std::string result = encoded;
    if (error_pos != 0) {
        result[error_pos - 1] = (result[error_pos - 1] == '0' ? '1' : '0');
    }

    for (int i = 1; i <= n; i++) {
        if (!isPowerOfTwo(i)) {
            decoded += result[i - 1];
        }
    }

    return decoded;
}

int main() {
    fast_io();
    int t;
    std::cin >> t;

    while (t--) {
        std::string s;
        std::cin >> s;
        std::cout << decodeHamming(s) << "\n";
    }

    return 0;
}