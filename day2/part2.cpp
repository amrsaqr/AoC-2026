#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <set>
using namespace std;

int calcDistance(const string& program) {
    static const string seq("roygbv");

    map<pair<char, char>, int> dist;
    for (int i = 0; i < 6; ++i) {
        for (int j = 0; j < 6; ++j) {
            auto key = make_pair(seq[i], seq[j]);
            if (j == i) {
                dist[key] = 6;
            } else if (j > i) {
                dist[key] = j - i;
            } else {
                dist[key] = j + 1 + 5 - i;
            }
        }
    }

    set<char> colors;
    map<char, int> colorsFreq;
    for (char color : program) {
        colors.emplace(color);
        ++colorsFreq[color];
    }

    char curr = 'r';
    vector<char> ordered;
    while (!colors.empty()) {
        char bestNext = 0;
        int bestNextDist = 0;
        for (char next : colors) {
            auto key = make_pair(curr, next);
            if (dist[key] > bestNextDist) {
                bestNext = next;
                bestNextDist = dist[key];
            }
        }
        ordered.emplace_back(bestNext);
        colors.erase(bestNext);
        curr = bestNext;
    }

    int total = 0;
    curr = 'r';
    for (char next : ordered) {
        int nextFreq = colorsFreq[next];
        total += dist[make_pair(curr, next)];
        total += (nextFreq - 1) * 6;
        curr = next;
    }

    return total;
}

int main() {
    ifstream file("input.txt");

    string program;
    file >> program;
    cout << calcDistance(program) << endl;

    return 0;
}