#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;


bool isValidSize(string& data, int k) {
    string pattern(k, '?');
    for (int i = 0; i < data.size(); ++i) {
        if (data[i] == '?') {
            continue;
        }
        if (pattern[i % k] != '?' && data[i] != pattern[i % k]) {
            return false;
        }
        pattern[i % k] = data[i];
    }              
    return true;
}


int main() {
    ifstream f("input4.txt");

    vector<string> grid;
    string line;

    int totalSize = 0;

    while (getline(f, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            break;
        }

        int k = 1;
        while (!isValidSize(line, k)) {
            ++k;
        }
        totalSize += k;
    }

    cout << totalSize << '\n';
}
