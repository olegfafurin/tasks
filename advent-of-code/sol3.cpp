#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;


int main() {
    ifstream f("input3.txt");

    vector<string> grid;
    string line;

    while (getline(f, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            grid.push_back(line);
        }
    }

    const int m = grid.size();
    const int n = grid[0].size(); // assume input is not empty
    
    int cnt = 0;

    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << grid[i][j];
        }
        cout << '\n';
    }

    cout << '\n';


    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (grid[i][j] != '#') {
                continue;
            }
            for (int t = 1; i + t < m && j + t < n; ++t) {
                if (grid[i + t][j] == '#' && grid[i][j + t] == '#' && grid[i + t][j + t] == '#') {
                    ++cnt;
                }
            }
        }
    }

    cout << cnt << '\n';
}
