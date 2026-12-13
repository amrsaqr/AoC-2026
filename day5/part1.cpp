#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_set>
using namespace std;

enum class Action {
    Append,
    Multiply,
    Divide,
    Replace,
    Octal,
    Backspace
};

struct Button {
    Action action;
    vector<int> values;

    Button(Action action) : action(action) {}
    Button(Action action, int value) : action(action), values({value}) {}
    Button(Action action, int value1, int value2) : action(action), values({value1, value2}) {}
};

int replace(int num, int a, int b) {
    string numStr = to_string(num);
    replace(numStr.begin(), numStr.end(), a + '0', b + '0');
    return stoi(numStr);
}

int toOctal(int num) {
    ostringstream oss;
    oss << std::oct << num;
    return stoi(oss.str());
}

int transform(int current, const Button& button) {
    switch (button.action) {
    case Action::Append:
        return current * 10 + button.values[0];
    case Action::Multiply:
        return current * button.values[0];
    case Action::Divide:
        return current / button.values[0];
    case Action::Replace:
        return replace(current, button.values[0], button.values[1]);
    case Action::Octal:
        return toOctal(current);
    case Action::Backspace:
        return current / 10;
    }

    return 0;
}

void solve(const vector<Button>& buttons, unordered_set<int>& nums, int steps, int current, int& total) {
    if (nums.find(current) == nums.end()) {
        total += current;
        nums.insert(current);
    }

    if (steps < 3) {
        for (const auto& button : buttons) {
            int next = transform(current, button);
            solve(buttons, nums, steps + 1, next, total);
        }
    }
}

int main() {
    ifstream file("input.txt");

    string input;
    vector<Button> buttons;
    while (file >> input) {
        if (input == "[oct]") {
            buttons.emplace_back(Action::Octal);
        } else if (input == "[bksp]") {
            buttons.emplace_back(Action::Backspace);
        } else if (input[1] == '*' || input[1] == '/') {
            int value = stoi(input.substr(2));
            buttons.emplace_back(input[1] == '*' ? Action::Multiply : Action::Divide, value);
        } else {
            size_t replaceIndex = input.find("->");
            if (replaceIndex == string::npos) {
                int value = stoi(input.substr(1));
                buttons.emplace_back(Action::Append, value);
            } else {
                int value1 = stoi(input.substr(1, replaceIndex));
                int value2 = stoi(input.substr(replaceIndex + 2));
                buttons.emplace_back(Action::Replace, value1, value2);
            }
        }
    }

    int total = 0;
    unordered_set<int> nums;
    solve(buttons, nums, 0, 0, total);
    cout << total << endl;

    return 0;
}