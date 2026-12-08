#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include <cstdint>
#include <cmath>


using namespace std;


char get(size_t n, uint64_t i) {
    while (i >= n) {
        cout << "get " << i << '\n';
        uint64_t k = ceil((sqrt(8 * (i + 1 - n) + 1) - 1) / 2); // min k: n + (1 + 2 + ... + k) > i;
        cout << "min k: " << k << " size: " << (n + k * (k + 1) / 2) << '\n';
        i = (k - 1) + (n + (k * (k + 1)) / 2 - 1 - i);
    }
    cout << "computed i " << i << "\n\n";
    return i;
}


int main() {
    ifstream f("input8.txt");

    string s;

    int totalSize = 0;

    getline(f, s);
    if (s.back() == '\r') {
        s.pop_back();
    }
    s = s.substr(s.rfind(' ') + 1);
    string buf;
    getline(f, buf);
    int pseudoStart = stoi(buf.substr(buf.rfind(' ') + 1));
    getline(f, buf);
    int length = stoi(buf.substr(buf.rfind(' ') + 1));

    uint64_t start = 100'000'000'000'000 + pseudoStart;

    cout << s << ' ' << start << ' ' << length << '\n';

    int n = s.size();
    string result;
    for (auto i = start - 1; i < start + length - 1; ++i) {
        cout << "Compute " << i << " for size " << n << '\n';
        result += s[get(n, i)];
    }
    cout << "Result:\n";
    cout << result << '\n';
}
