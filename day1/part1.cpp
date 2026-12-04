#include <iostream>
#include <fstream>
#include <string>
#include <vector>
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

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> best3;
    for (auto [id, cnt] : freq) {
        if (best3.size() < 3) {
            best3.emplace(cnt, id);
        } else {
            auto top = best3.top();
            if (top.first < cnt) {
                best3.pop();
                best3.emplace(cnt, id);
            }
        }
    }

    int result = 1;
    while (!best3.empty()) {
        result *= best3.top().second;
        best3.pop();
    }

    cout << result << endl;

    return 0;
}