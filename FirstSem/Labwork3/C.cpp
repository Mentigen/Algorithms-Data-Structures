#include <iostream> // O(t⋅n⋅k) && O(n⋅k)

/*
t — количество разрядов,
n — количество строк,
k — длина каждой строки.
*/

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

void radixSort(int k, int n, int t, char** strings) {
    for (int iter = 1; iter <= t; iter++) {
        int count[256] = {0};

        char sorted_strings[n][k] = {0};

        for (int i = 0; i < n; i++) {
            unsigned char current_char = strings[i][k - iter];
            count[current_char]++;
        }

        for (int i = 1; i < 256; i++) {
            count[i] += count[i - 1];
        }

        for (int i = n - 1; i >= 0; i--) {
            unsigned char current_char = strings[i][k - iter];
            int pos = --count[current_char];
            for (int j = 0; j < k; j++) {
                sorted_strings[pos][j] = strings[i][j];
            }
        }

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < k; j++) {
                strings[i][j] = sorted_strings[i][j];
            }
        }
    }
}

int main() {
    fast_io();

    int n, k, t;
    std::cin >> n >> k >> t;

    char** strings = new char*[n];
    for (int i = 0; i < n; i++) {
        strings[i] = new char[k];
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) {
            std::cin >> strings[i][j];
        }
    }

    radixSort(k, n, t, strings);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) {
            std::cout << strings[i][j];
        }
        std::cout << '\n';
    }

    for (int i = 0; i < n; i++) {
        delete[] strings[i];
    }
    delete[] strings;

    return 0;
}
