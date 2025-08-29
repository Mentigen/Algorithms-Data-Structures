#include <iostream>

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

int main() {
    fast_io();    
    int n;
    std::cin >> n;

    int maxBalance = 200000; 
    int leftBrackets[2 * maxBalance + 1] = {0};
    int rightBrackets[2 * maxBalance + 1] = {0};
    int zeroBalance = 0;

    for (int i = 0; i < n; ++i) {
        char bracket[200001]; 
        std::cin >> bracket;
        int balance = 0;
        int minBalance = 0;

        for (int j = 0; bracket[j] != '\0'; ++j) {
            if (bracket[j] == '(') {
                balance++;
            } else {
                balance--;
            }
            if (balance < minBalance) {
                minBalance = balance;
            }
        }

        if (balance == 0 && minBalance >= 0) {
            zeroBalance++;
        } else if (balance > 0 && minBalance >= 0) {
            leftBrackets[balance + maxBalance]++;
        } else if (balance < 0 && minBalance >= balance) {
            rightBrackets[-balance + maxBalance]++;
        }
    }

    int pairs = zeroBalance / 2;

    for (int i = 1; i <= maxBalance; ++i) {
        int left = leftBrackets[i + maxBalance];
        int right = rightBrackets[i + maxBalance];
        if (left < right) {
            pairs += left;
        } else {
            pairs += right;
        }
    }

    std::cout << pairs << std::endl;
    return 0;
}
