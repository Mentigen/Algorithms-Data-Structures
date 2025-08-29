#include <iostream>
#include <vector>
#include <string>

const int kTableCapacity = 524288;
const int kMaxRehashAttempts = 1000;

void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

class DualHashMap {
    struct Record {
        long long id = 0;
        int submissions[3] = {0, 0, 0};
        bool valid = false;
    };
    
    std::vector<Record> primary_storage;
    std::vector<Record> secondary_storage;
    
    long long calculate_hash(const std::string& text) const {
        const long long seed = 1479613362522019027ULL;
        const long long multiplier = 17519582505723888241ULL;
        
        long long result = seed;
        for (char byte : text) {
            result ^= byte;
            result *= multiplier;
        }
        return result;
    }
    
    int primary_index(long long key) const {
        return static_cast<int>(key & (kTableCapacity - 1));
    }
    
    int secondary_index(long long key) const {
        key = (~key) + (key << 21);
        key = key ^ (key >> 24);
        key = (key + (key << 3)) + (key << 8);
        key = key ^ (key >> 14);
        key = (key + (key << 2)) + (key << 4);
        key = key ^ (key >> 28);
        key = key + (key << 31);
        return static_cast<int>(key & (kTableCapacity - 1));
    }
    
    Record* locate_record(long long key) {
        int idx = primary_index(key);
        if (primary_storage[idx].valid && primary_storage[idx].id == key) {
            return &primary_storage[idx];
        }
        
        idx = secondary_index(key);
        if (secondary_storage[idx].valid && secondary_storage[idx].id == key) {
            return &secondary_storage[idx];
        }
        
        return nullptr;
    }
    
public:
    DualHashMap() : 
        primary_storage(kTableCapacity),
        secondary_storage(kTableCapacity) {}
    
    void register_submission(const std::string& filename, int student_idx) {
        long long key = calculate_hash(filename);
        Record* existing = locate_record(key);
        
        if (existing) {
            existing->submissions[student_idx]++;
            return;
        }
        
        Record new_record;
        new_record.id = key;
        new_record.submissions[student_idx] = 1;
        new_record.valid = true;
        
        bool use_primary = true;
        long long current_key = key;
        Record current_record = new_record;
        
        for (int attempt = 0; attempt < kMaxRehashAttempts; ++attempt) {
            int position = use_primary ? 
                primary_index(current_key) : 
                secondary_index(current_key);
                
            std::vector<Record>& target = use_primary ? 
                primary_storage : 
                secondary_storage;
            
            if (!target[position].valid) {
                target[position] = current_record;
                return;
            }
            
            std::swap(target[position], current_record);
            current_key = current_record.id;
            use_primary = !use_primary;
        }
    }
    
    void compute_final_scores(int result[3]) const {
        result[0] = result[1] = result[2] = 0;
        
        auto process_table = [&result](const std::vector<Record>& table) {
            for (const auto& entry : table) {
                if (!entry.valid) continue;
                
                int submitter_count = 0;
                for (int i = 0; i < 3; ++i) {
                    if (entry.submissions[i] > 0) submitter_count++;
                }
                
                if (submitter_count == 1) {
                    for (int i = 0; i < 3; ++i) {
                        if (entry.submissions[i] > 0) result[i] += 3;
                    }
                } else if (submitter_count == 2) {
                    for (int i = 0; i < 3; ++i) {
                        if (entry.submissions[i] > 0) result[i] += 1;
                    }
                }
            }
        };
        
        process_table(primary_storage);
        process_table(secondary_storage);
    }
};

int main() {
    fast_io();
    
    int file_count;
    std::cin >> file_count;
    
    DualHashMap solution_tracker;
    
    for (int student = 0; student < 3; ++student) {
        for (int i = 0; i < file_count; ++i) {
            std::string filename;
            std::cin >> filename;
            solution_tracker.register_submission(filename, student);
        }
    }
    
    int final_scores[3];
    solution_tracker.compute_final_scores(final_scores);
    
    std::cout << final_scores[0] << ' ' 
              << final_scores[1] << ' ' 
              << final_scores[2];
    
    return 0;
}
