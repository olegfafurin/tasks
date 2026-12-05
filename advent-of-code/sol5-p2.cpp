#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <functional>
#include <utility>
#include <queue>
#include <algorithm>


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
    ifstream f("input5.txt");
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

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> q;
    q.push({0,0});

    vector<int> dist(10000, 1e9);
    vector<pair<int, string>> last(10000, {-1, "none"});
    dist[0] = 0;
    last[0] = {0, "start"};
    
    while (!q.empty()) {
        const auto [d, x] = q.top();
        q.pop();
        if (dist[x] < d) {
            continue;
        }
        for (const auto& [f, repr]: transformations) {
            int y = f(x);
            if (y > 9999) {
                continue;
            }
            if (dist[y] > dist[x] + 1) {
                dist[y] = dist[x] + 1;
                last[y] = {x, repr};
                q.push({dist[y], y});
            }
        }
    }

    int totalValue = 0;
    for (int i = 0; i < 10000; ++i) {
        if (dist[i] != 1e9) {
            int x = i;
            vector<string> history;
            do {
                history.push_back(last[x].second);
                x = last[x].first;
            } while (last[x].second != "start");
            reverse(history.begin(), history.end());
            for (const auto& s: history) {
                cout << s << ' ';
            }
            cout << " = " << i << '\n';

            totalValue += i;
        }
    }

    cout << totalValue << '\n';
}
