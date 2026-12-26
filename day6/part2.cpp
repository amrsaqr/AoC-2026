#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <set>
using namespace std;

int getNextBestNeighbour(const unordered_map<int, set<int>>& edges, int from) {
    int least = 4;
    int best = -1;

    for (int to : edges.at(from)) {
        int count = edges.at(to).size();
        if (count < least) {
            least = count;
            best = to;
        }
    }

    return best;
}

int findCommonNeighbour(const unordered_map<int, set<int>>& edges, int a, int b) {
    for (int to : edges.at(a)) {
        if (edges.at(b).count(to)) {
            return to;
        }
    }

    return -1;
}

void cutTies(unordered_map<int, set<int>>& edges, int a, int b) {
    edges[a].erase(b);
    edges[b].erase(a);
}

void rotateGrid90(vector<vector<int>>& grid) {
    for (int s = 0, len = grid.size(), e = len - 1; len > 1; ++s, len -= 2, --e) {
        for (int i = s; i < e; ++i) {
            int temp = grid[s][i];
            grid[s][i] = grid[e - i + s][s];
            grid[e - i + s][s] = grid[e][e - i + s];
            grid[e][e - i + s] = grid[i][e];
            grid[i][e] = temp;
        }
    }
}

void flipGridHorizontal(vector<vector<int>>& grid) {
    int side = grid.size();
    int half = side / 2;
    for (int i = 0; i < side; ++i) {
        for (int j = 0; j < half; ++j) {
            swap(grid[i][j], grid[i][side - j - 1]);
        }
    }
}

void flipGridVertical(vector<vector<int>>& grid) {
    int side = grid.size();
    int half = side / 2;
    for (int j = 0; j < side; ++j) {
        for (int i = 0; i < half; ++i) {
            swap(grid[i][j], grid[side - i - 1][j]);
        }
    }
}

pair<int, int> findGridPos(const vector<vector<int>>& grid, int target) {
    for (int i = 0; i < grid.size(); ++i) {
        for (int j = 0; j < grid.size(); ++j) {
            if (grid[i][j] == target) {
                return {i, j};
            }
        }
    }

    return {-1, -1};
}

pair<int, int> posDiff(const pair<int, int>& a, const pair<int, int>& b) {
    return {a.first - b.first, a.second - b.second};
}

bool isCorrectOrientation(const vector<vector<int>>& grid, const pair<int, int>& onePos, const pair<int, int>& twoPos, const pair<int, int>& threePos) {
    auto oneGridPos = findGridPos(grid, 1);
    auto twoGridPos = findGridPos(grid, 2);
    auto threeGridPos = findGridPos(grid, 3);

    bool isOneToTwoDiffSame = posDiff(oneGridPos, twoGridPos) == posDiff(onePos, twoPos);
    bool isTwoToThreeDiffSame = posDiff(twoGridPos, threeGridPos) == posDiff(twoPos, threePos);

    return isOneToTwoDiffSame && isTwoToThreeDiffSame;
}

pair<int, int> findTargetCoordinates(unordered_map<int, set<int>>& edges, const pair<int, int>& onePos, const pair<int, int>& twoPos, const pair<int, int>& threePos, int target) {
    // figure out the side length of the square
    int squareSide = static_cast<int>(sqrt(edges.size()));
    vector grid(squareSide, vector<int>(squareSide));

    // find a corner
    int corner = -1;
    for (const auto& [from, tos] : edges) {
        if (tos.size() == 2) {
            corner = from;
            break;
        }
    }

    // flood fill from the corner, going up-down, and left-right
    grid[0][0] = corner;

    // fill top most row
    for (int j = 1; j < squareSide; ++j) {
        int left = grid[0][j - 1];
        int next = getNextBestNeighbour(edges, left);
        cutTies(edges, left, next);
        grid[0][j] = next;
    }

    // fill left most column
    for (int i = 1; i < squareSide; ++i) {
        int up = grid[i - 1][0];
        int next = getNextBestNeighbour(edges, up);
        cutTies(edges, up, next);
        grid[i][0] = next;
    }

    // fill remaining
    for (int i = 1; i < squareSide; ++i) {
        for (int j = 1; j < squareSide; ++j) {
            int up = grid[i - 1][j];
            int left = grid[i][j - 1];
            int next = findCommonNeighbour(edges, up, left);
            cutTies(edges, up, next);
            cutTies(edges, left, next);
            grid[i][j] = next;
        }
    }

    // check all rotations, and for each rotation try a horizontal flip and a vertical flip
    for (int t = 0; t < 4; ++t) {
        if (isCorrectOrientation(grid, onePos, twoPos, threePos)) {
            break;
        }

        flipGridHorizontal(grid);
        if (isCorrectOrientation(grid, onePos, twoPos, threePos)) {
            break;
        }
        flipGridHorizontal(grid);

        flipGridVertical(grid);
        if (isCorrectOrientation(grid, onePos, twoPos, threePos)) {
            break;
        }
        flipGridVertical(grid);

        rotateGrid90(grid);
    }

    // when a good orientation is found, calculate the target coordinates using any reference point
    auto oneGridPos = findGridPos(grid, 1);
    auto targetGridPos = findGridPos(grid, target);
    auto oneToTargetDiff = posDiff(oneGridPos, targetGridPos);
    return posDiff(onePos, oneToTargetDiff);
}

int main() {
    ifstream file("input.txt");

    unordered_map<int, set<int>> edges;
    string line;
    while (file >> line) {
        size_t pos;
        int from = stoi(line, &pos);

        while (pos != line.length()) {
            line = line.substr(pos + 1);
            int to = stoi(line, &pos);
            edges[from].insert(to);
            edges[to].insert(from);
        }
    }

    auto targetPos = findTargetCoordinates(edges, {47, 30}, {29, 59}, {56, 35}, 2026);
    cout << targetPos.first << ',' << targetPos.second << endl;

    return 0;
}