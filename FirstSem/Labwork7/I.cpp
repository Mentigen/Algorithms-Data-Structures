#include <iostream> // O(n * k) O(k)
#include <vector>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

const int MOD = 1000000001;
const int MAXK = 1004;

int main() {
    fast_io();

    int n, k;
    std::cin >> n >> k;

    int dp[2][MAXK];
    int next_dp[2][MAXK];
    
    for (int d = 1; d <= 9; d++) {
        dp[d & 1][d % k]++;
    }

    for (int len = 2; len <= n; len++) {
        for (int r = 0; r < k; r++) {
            next_dp[0][r] = next_dp[1][r] = 0;
        }

        for (int r = 0; r < k; r++) {
            if (dp[0][r] || dp[1][r]) {
                for (int d = (len == n ? 1 : 0); d <= 9; d++) {
                    int new_r = (r * 10 + d) % k;
                    for (int parity = 0; parity <= 1; parity++) {
                        if (dp[parity][r] && (parity ^ (d & 1))) {
                            next_dp[d & 1][new_r] = (next_dp[d & 1][new_r] + dp[parity][r]) % MOD;
                        }
                    }
                }
            }
        }

        for (int r = 0; r < k; r++) {
            dp[0][r] = next_dp[0][r];
            dp[1][r] = next_dp[1][r];
        }
    }

    int result = (dp[0][0] + dp[1][0]) % MOD;
    std::cout << result << "\n";
    return 0;
}
