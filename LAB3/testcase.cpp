#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <fstream>

std::vector<std::pair<char, int>> generate_random_operations(int n, int max_key) {
    std::vector<std::pair<char, int>> operations;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, max_key);
    std::uniform_int_distribution<> op_dis(0, 2);
    std::vector<char> op_types = {'A', 'B', 'C'};

    for (int i = 0; i < n; ++i) {
        char op_type = op_types[op_dis(gen)];
        int key = dis(gen);
        operations.emplace_back(op_type, key);
    }

    return operations;
}

std::vector<std::pair<char, int>> generate_locality_operations(int n, int max_key, double locality_factor) {
    std::vector<std::pair<char, int>> operations;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);
    std::vector<int> local_keys;

    int local_keys_count = static_cast<int>(n * locality_factor);
    for (int i = 0; i < local_keys_count; ++i) {
        local_keys.push_back(gen() % max_key);
    }

    //生成局部性操作
    for (int i = 0; i < n; ++i) {
        char op_type;
        if (dis(gen) < locality_factor) {
            op_type = 'C';  // More likely to be a search operation
        } else {
            op_type = 'A';  // Otherwise, an insert operation
        }
        int key = local_keys[gen() % local_keys.size()];
        operations.emplace_back(op_type, key);
    }

    //所有局部key都被访问至少一次
    for (int key : local_keys) {
        operations.emplace_back('A', key);
    }

    //打乱
    std::shuffle(operations.begin(), operations.end(), gen);

    return operations;
}

void write_operations_to_file(const std::vector<std::pair<char, int>>& operations, const std::string& filename) {
    std::ofstream file(filename);
    if (file.is_open()) {
        file << operations.size() << std::endl;
        for (const auto& op : operations) {
            file << op.first << ' ' << op.second << std::endl;
        }
        file.close();
    } else {
        std::cerr << "Unable to open file: " << filename << std::endl;
    }
}

int main() {
    const int n = 1000000;  // 操作数
    const int max_key = 8500000;  // 最大值
    const double locality_factor = 0.2;  // 局部性因子

    auto random_operations = generate_random_operations(n, max_key);
    auto locality_operations = generate_locality_operations(n, max_key, locality_factor);

    write_operations_to_file(random_operations, "random_operations.txt");
    write_operations_to_file(locality_operations, "locality_operations.txt");

    return 0;
}