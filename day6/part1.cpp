#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <queue>
using namespace std;

int findGridCenter(const unordered_map<int, vector<int>>& edges) {
    unordered_set<int> seen;
    queue<int> q;
    for (const auto& [from, tos] : edges) {
        if (tos.size() < 4) {
            q.push(from);
            seen.insert(from);
        }
    }

    while (q.size() > 1) {
        int from = q.front();
        q.pop();

        for (int to : edges.at(from)) {
            if (seen.find(to) == seen.end()) {
                q.push(to);
                seen.insert(to);
            }
        }
    }

    return q.front();
}

int main() {
    ifstream file("input.txt");

    unordered_map<int, vector<int>> edges;
    string line;
    while (file >> line) {
        size_t pos;
        int from = stoi(line, &pos);

        while (pos != line.length()) {
            line = line.substr(pos + 1);
            int to = stoi(line, &pos);
            edges[from].emplace_back(to);
            edges[to].emplace_back(from);
        }
    }

    cout << findGridCenter(edges) << endl;

    return 0;
}