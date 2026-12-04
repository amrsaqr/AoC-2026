#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <queue>
using namespace std;

int main() {
    ifstream file("input.txt");

    int n;
    unordered_map<int, int> freq;
    while (file >> n) {
        ++freq[n];
    }

    priority_queue<pair<int, int>> least3;
    for (auto [id, cnt] : freq) {
        if (least3.size() < 3) {
            least3.emplace(cnt, id);
        } else {
            auto top = least3.top();
            if (top.first > cnt) {
                least3.pop();
                least3.emplace(cnt, id);
            }
        }
    }

    int result = 1;
    while (!least3.empty()) {
        result *= least3.top().second;
        least3.pop();
    }

    cout << result << endl;

    return 0;
}