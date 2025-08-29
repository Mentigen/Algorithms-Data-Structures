#include <iostream> // O(max(|s1|, |s2|)) O(1)
#include <string>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

int main() {
    fast_io();
    
    long long n, m, k;
    std::cin >> n >> m >> k;
    
    std::string s1, s2;
    std::cin >> s1 >> s2;
    
    long long pos1 = 0, pos2 = 0;
    long long count1 = 0, count2 = 0;
    long long curr_char1 = 0, curr_char2 = 0;
    long long total_diff = 0;
    long long len1 = 0, len2 = 0;
    
    while (pos1 < s1.length() || pos2 < s2.length()) {
        if (count1 == 0 && pos1 < s1.length()) {
            curr_char1 = s1[pos1++];
            count1 = 0;
            while (pos1 < s1.length() && isdigit(s1[pos1])) {
                count1 = count1 * 10 + (s1[pos1] - '0');
                pos1++;
            }
            len1 += count1;
        }
        
        if (count2 == 0 && pos2 < s2.length()) {
            curr_char2 = s2[pos2++];
            count2 = 0;
            while (pos2 < s2.length() && isdigit(s2[pos2])) {
                count2 = count2 * 10 + (s2[pos2] - '0');
                pos2++;
            }
            len2 += count2;
        }
        
        if (len1 > len2 && count2 == 0) break;
        if (len2 > len1 && count1 == 0) break;
        
        long long min_count = std::min(count1, count2);
        if (curr_char1 != curr_char2) {
            total_diff += min_count;
        }
        
        count1 -= min_count;
        count2 -= min_count;
        
        if (total_diff > k) break;
    }
    
    if (len1 != len2 || total_diff > k) {
        std::cout << "No";
    } else {
        std::cout << "Yes";
    }
    
    return 0;
}