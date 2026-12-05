#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <functional>
#include <utility>


using namespace std;
using Transform = std::function<int(int)>;    


int decToOct(int x) {
    int ans = 0, mult = 1;
    while (x > 0) {
        int octDigit = x % 8;
        x /= 8;
        ans += mult * octDigit;
        mult *= 10;
    }
    return ans;
}

int replace(int x, int lhs, int rhs) {
    int ans = 0, mult = 1;
    do {
        int digit = x % 10;
        x /= 10;
        if (digit == lhs) {
            digit = rhs;
        }
        ans += digit * mult;
        mult *= 10;
    } while (x > 0);
    return ans;
}


Transform parseTransform(string s) {
    if (s.find("bksp") == 0) {
        return [] (int x) { return x / 10; };
    } else if (s.find("oct") == 0) {
        return decToOct;
    } else if (s[0] == '/') {
        int divisor = s[1] - '0';
        return [divisor] (int x) { return x / divisor; };
    } else if (s[0] == '*') {
        int mult = s[1] - '0';
        return [mult] (int x) { return x * mult; };
    } else if (s.substr(1,2) == "->") {
        int lhs = s[0] - '0';
        int rhs = s[3] - '0';
        return [lhs, rhs] (int x) { return replace(x, lhs, rhs); };
    } else {
        int digit = s[0] - '0';
        return [digit] (int x) { return x * 10 + digit; };
    }
}


int main() {
    ifstream f("input5-test.txt");
    string line;

    getline(f, line);

    istringstream iss(line);
    vector<pair<Transform, string>> transformations;
    vector<string> repr;
    string token;
    
    while (iss >> token) {
        string instruction = token.substr(1,token.size() - 2);
        cout << "parsing " << instruction << '\n';
        transformations.push_back({parseTransform(instruction), token});
    }


    vector<int> visited(1000, -1);
    visited[0] = 0;
    const int stepLimit = 3;
    int totalValue = 0;
    vector<string> ops;
    auto dfs = [&] (this auto dfs, int x) -> void {
        visited[x] = ops.size();
        cout << "0 ";
        for (const auto& op: ops) {
            cout << op  << ' ';
        }
        cout << "= " << x << '\n';
        for (const auto& [f, repr]: transformations) {
            int y = f(x);
            if ((visited[y] == -1 || visited[y] > ops.size() + 1) && ops.size() < stepLimit) {
                ops.push_back(repr);
                dfs(y);
                ops.pop_back();
            }
        }
    };

    dfs(0);

    for (int i = 0; i < 1000; ++i) {
        if (visited[i] != -1) {
            if (visited[i] > stepLimit) {
                cout << "ERROR: too many operations at " << i << " : " << visited[i] << '\n';
            }
            totalValue += i;
        }
    }

    cout << totalValue << '\n';
}
