#include <iostream>
#include <fstream>
#include <string>
using namespace std;

bool lengthValid(const string& barcode, int len) {
    for (int i = 0; i < len; ++i) {
        char color = 0;
        for (int j = i; j < barcode.length(); j += len) {
            if (barcode[j] == '?') {
                continue;
            }

            if (!color) {
                color = barcode[j];
            } else if (barcode[j] != color) {
                return false;
            }
        }
    }

    return true;
}

int minimumInstructions(const string& barcode) {
    for (int len = 1; len < barcode.length(); ++len) {
        if (lengthValid(barcode, len)) {
            return len;
        }
    }

    return barcode.length();
}

int main() {
    ifstream file("input.txt");

    string barcode;
    int total = 0;
    while (file >> barcode) {
        total += minimumInstructions(barcode);
    }

    cout << total << endl;

    return 0;
}