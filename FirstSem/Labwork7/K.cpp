#include <iostream>
#include <vector>
#include <algorithm>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct House {
    int age;
    int pos;
    House(int a, int p) : age(a), pos(p) {}
};

int main() {
    fast_io();
    int n;
    std::cin >> n;
    
    std::vector<House> houses;
    for(int i = 0; i < n; i++) {
        int age;
        std::cin >> age;
        houses.push_back(House(age, i + 1));
    }
    
    std::sort(houses.begin(), houses.end(), 
        [](const House& a, const House& b) {
            return a.age < b.age || (a.age == b.age && a.pos < b.pos);
        });
    
    int total_time = 0;
    int current_pos = 1;
    
    for(const House& house : houses) {
        total_time += std::abs(house.pos - current_pos);
        total_time += 1;
        current_pos = house.pos;
    }
    
    std::cout << total_time;
    
    return 0;
}