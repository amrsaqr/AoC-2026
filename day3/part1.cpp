#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int calcSquares(const vector<string> &grid) {
    int r = grid.size();
    int c = grid[0].size();

    int squares = 0;
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) {
            if (grid[i][j] == '#') {
                for (int s = 1; i + s < r && j + s < c; ++s) {
                    if (grid[i + s][j] == '#' && grid[i][j + s] == '#' && grid[i + s][j + s] == '#') {
                        ++squares;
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