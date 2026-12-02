#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>


using namespace std;


int main() {
    ifstream f("input1.txt");
    auto cnt = vector<int>(1000, 0);
    int value;
    int ans = 1;
    while (f >> value) {
        ++cnt[value];
    }
    for (int i = 0; i < 1000; ++i) {
        if (cnt[i] == 0) {
            cnt[i] = 1e9;
        }
    }
    for (int t = 0; t < 3; ++t) {
        auto it = min_element(cnt.begin(), cnt.end());
        cout << t + 1 << "'th min: " << it - cnt.begin() << " with count " << *it << ";\n";
        ans *= (it - cnt.begin());
        *it = 1e9;
    }
    cout << ans << '\n';
}
