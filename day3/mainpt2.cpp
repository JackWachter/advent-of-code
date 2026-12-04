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

    std::vector<std::pair<int, int>> trees;

    int height = forest.size();
    int width = forest[0].size();

    // Collect all tree coordinates
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (forest[y][x] == '#') {
                trees.push_back({x, y});
            }
        }
    }

    int total = 0;

    // Check if a coordinate contains a tree
    auto isTree = [&](int x, int y) {
        return x >= 0 && x < width &&
            y >= 0 && y < height &&
            forest[y][x] == '#';
    };

    // Check every ordered pair of trees
    for (auto [x1, y1] : trees) {
        for (auto [x2, y2] : trees) {
            if (x1 == x2 && y1 == y2) {
                continue;
            }

            int dx = x2 - x1;
            int dy = y2 - y1;

            int x3 = x1 - dy;
            int y3 = y1 + dx;

            int x4 = x2 - dy;
            int y4 = y2 + dx;

            if (isTree(x3, y3) && isTree(x4, y4)) {
                total++;
            }
        }
    }

    std::cout << total / 4;
}