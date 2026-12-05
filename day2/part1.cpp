#include <iostream>
#include <fstream>
#include <string>
#include <map>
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

    int total = 0;
    char curr = 'r';
    for (char next : program) {
        total += dist[{curr, next}];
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