#include <fstream>
#include <iostream>
#include <unordered_map>
#include <array>
#include <iterator>
#include <algorithm>

int main() {
    std::ifstream file("data.txt");
    if (!file.is_open()) {
        std::cerr << "Error: did not open file";
        return 1;
    }

    int id;
    std::unordered_map<int, int> occurs;
    std::array<int, 3> top{};

    while (file >> id) {
        occurs[id]++;

        // Reorder if already in array
        auto it = std::find(top.begin(), top.end(), id);
        if (it != std::end(top)) {
            int loc = std::distance(top.begin(), it);
            while (loc - 1 >= 0 && occurs[top[loc]] > occurs[top[loc - 1]]) {
                int temp = top[loc - 1];
                top[loc - 1] = top[loc];
                top[loc] = temp;
                loc -= 1;
            }
        }

        // Add to array if beats worst
        else if (occurs[top.back()] < occurs[id]) {
            top.back() = id;
            int loc = top.size() - 1;
            while (loc - 1 >= 0 && occurs[top[loc]] > occurs[top[loc - 1]]) {
                int temp = top[loc - 1];
                top[loc - 1] = top[loc];
                top[loc] = temp;
                loc -= 1;
            }
        }
    }

    // Product of top
    long long output = 1;
    for (int num : top) {
        output = output * num;
    }
    std::cout << output;
}