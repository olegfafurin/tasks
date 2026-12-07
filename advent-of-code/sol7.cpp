#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <functional>
#include <utility>
#include "position.h"


using namespace std;

void parsePosition(string s, unordered_map<string, unique_ptr<Position>>& data) {
    auto i = s.find(' ');
    string id = s.substr(0, i);

    i += 4;
    if (s.find("at", i) == i) {
        i += 3;
        int x, y;
        istringstream iss(s.substr(i));
        iss >> x;
        cout << "x " << x << " y ";
        char delim;
        iss >> delim;
        iss >> y;
        cout << y << '\n';
        data[id] = make_unique<AbsolutePosition>(x, y);
    } else if (s.find("between", i) == i) {
        i += 8;
        auto pos = s.find(' ', i);
        string p1 = s.substr(i, pos - i);
        i = pos + 5;
        string p2 = s.substr(i);
        data[id] = make_unique<MiddlePosition>(p1, p2);
    } else {
        int sgn1 = s[i++] == '-' ? -1 : 1;
        string p = s.substr(s.rfind(' ') + 1);
        istringstream iss(s.substr(i));
        int dx, dy;
        iss >> dx;
        char delim;
        iss >> delim;
        iss >> delim;
        int sgn2 = delim == '-' ? -1 : 1;
        iss >> dy;
        data[id] = make_unique<RelativePosition>(p, sgn1 * dx, sgn2 * dy);
    }
}


int main() {
    ifstream f("input7.txt");
    string line;
    unordered_map<string, unique_ptr<Position>> data;

    while (getline(f, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            break;
        }
        parsePosition(line, data);
    }

    PositionRepository repo(move(data));
    auto pos2 = repo.get("SHOVEL");
    cout << pos2.first << ',' << pos2.second << '\n';
}
