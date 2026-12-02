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
    for (int t = 0; t < 3; ++t) {
        auto it = max_element(cnt.begin(), cnt.end());
        cout << t + 1 << "'th max: " << it - cnt.begin() << " with count " << *it << ";\n";
        ans *= (it - cnt.begin());
        *it = 0;
    }
    cout << ans << '\n';
}
