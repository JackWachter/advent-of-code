#include <fstream>
#include <iostream>
#include <unordered_map>
#include <iterator>
#include <queue>

int main() {
    std::ifstream file("data.txt");
    if (!file.is_open()) {
        std::cerr << "Error: did not open file";
        return 1;
    }

    int id;
    std::unordered_map<int, int> occurs;
    std::priority_queue<std::pair<int, int>> pq; //occur, id

    while (file >> id) {
        occurs[id]++;
    }

    for (auto num : occurs) {
        id = num.first;
        if (pq.size() < 3)
            pq.push({occurs[id], id});
        else if (pq.top().first > occurs[id]) {
            pq.pop();
            pq.push({occurs[id], id});
        }
    }

    // Product of low
    long long output = 1;
    while (!pq.empty()) {
        auto val = pq.top();
        output *= val.second;
        pq.pop();
    }
    std::cout << output;
}