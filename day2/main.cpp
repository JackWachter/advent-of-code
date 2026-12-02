#include <fstream>
#include <iostream>
#include <array>
#include <iterator>
#include <algorithm>
#include <unordered_map>

int main() {
    std::ifstream file("data.txt");
    if (!file.is_open()) {
        std::cout << "Could not open file";
        return 1;
    }

    std::array<char, 6> colors {'r', 'o', 'y', 'g', 'b', 'v'};
    int pos = 0;
    int instruction_pos = 0;
    int curr_dist = 0;
    int distance = 0;

    // Convert input to a string
    std::string input;
    file >> input;

    for (char instruction : input) {
        // get the position of the instruction in the colors array
        auto it = std::find(std::begin(colors), std::end(colors), instruction);
        instruction_pos = std::distance(std::begin(colors), it);

        // Calc distance from current
        if (pos < instruction_pos) {
            curr_dist = instruction_pos - pos;
        }
        else {
            curr_dist = colors.size() - abs(pos - instruction_pos);
        }
        distance += curr_dist;
        pos = instruction_pos;
    }

    std::cout << distance;
}