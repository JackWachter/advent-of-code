#include <fstream>
#include <vector>
#include <iostream>

int main() {
    std::ifstream file("data.txt");
    if (!file.is_open()) {
        return -1;
    }

    // Extract map into 2D array
    std::string line;
    std::vector<std::vector<char>> forest;

    while (getline(file, line)) {
        std::vector<char> row;
        for (char space : line) {
            row.push_back(space);
        }
        forest.push_back(row);
    }

    int total = 0;

    // For loop around each row
    for (int i = 0; i < static_cast<int>(forest.size()); i++) {
        std::vector<char> row = forest[i];
        // Inside each row use 2 pointers to check every pair
        int cur = 0;
        int right = 1;
        while (cur < static_cast<int>(row.size()) && right <= static_cast<int>(row.size())) {
            if (row[cur] != '#' || right == static_cast<int>(row.size())) {
                cur += 1;
                right = cur + 1;
                continue;
            }
            if (row[right] != '#') {
                right += 1;
                continue;
            }
            // Check if lower trees exist
            int dist = right - cur;
            if (i + dist >= static_cast<int>(forest.size())) {
                right += 1;
                continue;
            }
            if (forest[i + dist][cur] != '#' || forest[i + dist][right] != '#') {
                right += 1;
                continue;
            }
            total += 1;
            right += 1;
        }

    }

    std::cout << total;
}
