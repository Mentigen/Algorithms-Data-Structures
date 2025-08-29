#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

class StudentGroup {
private:
    std::vector<std::pair<int, int>> studentData;
    
public:
    void addStudent(int id, int score) {
        studentData.emplace_back(id, score);
    }
    
    void removeStudent(int id) {
        auto it = std::find_if(studentData.begin(), studentData.end(),
                             [id](const auto& pair) { return pair.first == id; });
        
        if (it != studentData.end()) {
            studentData.erase(it);
        }
    }
    
    int getAverage() const {
        if (studentData.empty()) return 0;
        
        int total = std::accumulate(studentData.begin(), studentData.end(), 0,
                                  [](int sum, const auto& pair) { return sum + pair.second; });
        
        return total / studentData.size();
    }
    
    int getMaxScore() const {
        if (studentData.empty()) return 0;
        
        return std::max_element(studentData.begin(), studentData.end(),
                              [](const auto& a, const auto& b) { return a.second < b.second; })->second;
    }
};

int main() {
    fast_io();
    
    int groupCount, queryCount;
    std::cin >> groupCount >> queryCount;
    
    std::vector<StudentGroup> groups(groupCount + 1);
    
    for (int i = 0; i < queryCount; ++i) {
        char operation;
        int groupId;
        std::cin >> operation >> groupId;
        
        switch (operation) {
            case 'a': {
                std::cout << groups[groupId].getAverage() << '\n';
                break;
            }
            case '-': {
                int studentId;
                std::cin >> studentId;
                groups[groupId].removeStudent(studentId);
                break;
            }
            case '+': {
                int studentId, points;
                std::cin >> studentId >> points;
                groups[groupId].addStudent(studentId, points);
                break;
            }
            case 'm': {
                std::cout << groups[groupId].getMaxScore() << '\n';
                break;
            }
            default:
                return -1;
        }
    }
    
    return 0;
}
