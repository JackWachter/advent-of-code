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

    // Get count of occurences of every color
    std::unordered_map<char, int> color_occurs;
    // Convert input to a string
    std::string input;
    file >> input;
    for (char color : input) {
        color_occurs[color]++;
    }
    // arrange r -> v -> b -> g -> y -> o
    std::array<char, 6> colors_ordered {'r', 'v', 'b', 'g', 'y', 'o'};
    // build new input
    std::string ordered_input;
    for (char color : colors_ordered) {
        ordered_input.append(color_occurs[color], color);
    }

    std::array<char, 6> colors {'r', 'o', 'y', 'g', 'b', 'v'};
    int pos = 0;
    int instruction_pos = 0;
    int curr_dist = 0;
    int distance = 0;

    for (char instruction : ordered_input) {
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

    std::cout << distance << '\n';
}