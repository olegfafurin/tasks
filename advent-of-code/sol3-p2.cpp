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


    for (int x = 0; x < m; ++x) {
        for (int y = 0; y < n; ++y) {
            if (grid[x][y] != '#') {
                continue;
            }
            for (int dx = 0; x + dx < m; ++dx) {
                for (int dy = 1; y + dy < n; ++dy) {
                    if (grid[x + dx][y + dy] == '#' && x + dy < m && y - dx >= 0 && grid[x + dy][y - dx] == '#' && x + dx + dy < m && y + dy - dx >= 0 && grid[x + dx + dy][y + dy - dx] == '#') {
                        ++cnt;
                    }
                }
            }
        }
    }


    cout << cnt << '\n';
}
