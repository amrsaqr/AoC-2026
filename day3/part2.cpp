#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int calcSquares(const vector<string> &grid) {
    int r = grid.size();
    int c = grid[0].size();

    vector<pair<int, int>> trees;
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) {
            if (grid[i][j] == '#') {
                trees.emplace_back(i, j);
            }
        }
    }

    int squares = 0;
    for (const auto& tree1 : trees) {
        for (const auto& tree2 : trees) {
            if (tree1 != tree2) {
                int i1 = tree1.first;
                int j1 = tree1.second;
                int i2 = tree2.first;
                int j2 = tree2.second;

                if (i1 <= i2 && j1 < j2) {
                    int di = i2 - i1;
                    int dj = j2 - j1;
                    int i3 = i2 + dj;
                    int j3 = j2 - di;
                    if (i3 >= 0 && i3 < r && j3 >= 0 && j3 < c && grid[i3][j3] == '#') {
                        int i4 = i3 - di;
                        int j4 = j3 - dj;
                        if (i4 >= 0 && i4 < r && j4 >= 0 && j4 < c && grid[i4][j4] == '#') {
                            ++squares;
                        }
                    }
                }
            }
        }
    }

    return squares;
}

int main() {
    ifstream file("input.txt");

    vector<string> grid;
    string row;
    while (getline(file, row)) {
        grid.push_back(row);
    }

    cout << calcSquares(grid) << endl;

    return 0;
}
