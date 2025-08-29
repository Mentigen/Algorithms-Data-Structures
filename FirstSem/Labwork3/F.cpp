#include <iostream> // O(N*log(max)) && O(N)

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

int main() {
    fast_io();
    int n, k;
    std::cin >> n >> k;

    int chairs[10000];
    for (int i = 0; i < n; i++) {
        std::cin >> chairs[i];
    }

    int min = 1, max = chairs[n - 1] - chairs[0];
    int result = 0;

    while (min <= max) {
        int mid = (max + min) / 2;
        int last_pos = chairs[0];
        int count = 1;

        for (int i = 1; i < n; i++) {
            if (chairs[i] - last_pos >= mid) {
                count++;
                last_pos = chairs[i];
                if (count == k) break;
            }
        }

        if (count >= k) {
            result = mid;
            min = mid + 1; 
        } else {
            max = mid - 1; 
        }
    }

    std::cout << result << std::endl;
    return 0;
}
