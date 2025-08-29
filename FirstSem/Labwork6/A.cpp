#include <iostream>
using std::cin;
using std::cout;

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

int main() {
    fast_io();
    
    int n;
    cin >> n;
    int a[n + 1];
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    for (int i = 1; i <= n / 2; ++i) {
        if (2 * i <= n && a[i] > a[2 * i]) {
            cout << "NO\n";
            return 0;
        }
        if (2 * i + 1 <= n && a[i] > a[2 * i + 1]) {
            cout << "NO\n";
            return 0;
        }
    }

    cout << "YES\n";
    return 0;
}
