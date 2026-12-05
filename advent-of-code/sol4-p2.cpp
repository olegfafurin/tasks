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
    string data;

    while (getline(f, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            break;
        }
        data += line;
    }

    int k = 1;
    while (!isValidSize(data, k)) {
        ++k;
    }

    cout << k << '\n';
}
