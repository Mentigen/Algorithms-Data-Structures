#include <iostream> // NLogN n

const int MAXN = 10000000;

int n;
int *pre, *in, *post;

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct Frame {
    int preStart, preEnd, inStart, inEnd, postStart, postEnd;
};

int lowerBound(int *arr, int left, int right, int target) {
    int original_left = left;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    if (left >= original_left && arr[left] == target) {
        return left;
    } else {
        return -1;
    }
}

int main() {
    fast_io();

    std::cin >> n;

    pre = new int[n];
    in = new int[n];
    post = new int[n];

    for (int i = 0; i < n; ++i) std::cin >> pre[i];
    for (int i = 0; i < n; ++i) std::cin >> in[i];
    for (int i = 0; i < n; ++i) std::cin >> post[i];

    Frame *stack = new Frame[n];
    int top = 0;

    stack[top++] = {0, n, 0, n, 0, n};

    bool isValid = true;

    while (top > 0) {
        Frame frame = stack[--top];

        int preStart = frame.preStart, preEnd = frame.preEnd;
        int inStart = frame.inStart, inEnd = frame.inEnd;
        int postStart = frame.postStart, postEnd = frame.postEnd;

        if (preStart >= preEnd) continue;

        int rootValue = pre[preStart];

        int rootIndexInOrder = lowerBound(in, inStart, inEnd, rootValue);

        if (rootIndexInOrder == -1) {
            isValid = false;
            break;
        }

        int leftSize = rootIndexInOrder - inStart;
        int rightSize = inEnd - rootIndexInOrder - 1;

        if (post[postEnd - 1] != rootValue) {
            isValid = false;
            break;
        }

        if (rightSize > 0) {
            stack[top++] = {
                preStart + 1 + leftSize, preEnd,
                rootIndexInOrder + 1, inEnd,
                postStart + leftSize, postEnd - 1
            };
        }

        if (leftSize > 0) {
            stack[top++] = {
                preStart + 1, preStart + 1 + leftSize,
                inStart, rootIndexInOrder,
                postStart, postStart + leftSize
            };
        }
    }

    if (isValid) {
        std::cout << "YES\n";
    } else {
        std::cout << "NO\n";
    }

    delete[] pre;
    delete[] in;
    delete[] post;
    delete[] stack;

    return 0;
}
