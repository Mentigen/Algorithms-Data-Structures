#include <iostream>  // O(N2 * log(1/eps)) ~ O(N2) && O(N)

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct Fraction {
    int numerator;
    int denominator;
};

bool isLess(const Fraction& a, const Fraction& b) {
    return ((long)a.numerator * b.denominator) <
           ((long)a.denominator * b.numerator);
}

int countFractionsLessThan(int n, int* arr, long double value) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        for (int j = n - 1; j > i; --j) {
            if ((long double)(arr[i]) < value * arr[j]) {
                count++;
            } else {
                break;
            }
        }
    }
    return count;
}

int main() {
    fast_io();

    int n, k;
    std::cin >> n >> k;

    int* arr = new int[n];
    for (int i = 0; i < n; i++) {
        std::cin >> arr[i];
    }

    long double low = 0.0;
    long double high = 1.0;
    const long double epsilon = 0.000000001;
    long double mid = 0.0;

    while (high - low > epsilon) {
        mid = (low + high) / 2.0;
        if (countFractionsLessThan(n, arr, mid) >= k) {
            high = mid;
        } else {
            low = mid;
        }
    }

    Fraction closestLower = {0, 1};
    Fraction closestUpper = {1, 1};

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            long double fractionValue = (long double)(arr[i]) / arr[j];
            if (fractionValue < mid) {
                continue;
            }
            Fraction current = {arr[i], arr[j]};
            if (isLess(current, closestUpper)) {
                closestUpper = current;
            }
        }
    }

    long double lowerValue =
        (long double)(closestLower.numerator) / closestLower.denominator;
    long double upperValue =
        (long double)(closestUpper.numerator) / closestUpper.denominator;

    long double distanceLower = mid - lowerValue;
    long double distanceUpper = upperValue - mid;

    if (distanceLower < distanceUpper) {
        std::cout << closestLower.numerator << ' ' << closestLower.denominator
                  << '\n';
    } else {
        std::cout << closestUpper.numerator << ' ' << closestUpper.denominator
                  << '\n';
    }

    delete[] arr;

    return 0;
}
