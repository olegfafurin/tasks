#include <fstream>
#include <iostream>


using namespace std;


int main() {
    ifstream f("input2.txt");
    char sym[6] = {'r', 'v', 'b', 'g', 'y', 'o'};
    int cnt[6] = {0};
    char cur;
    while (f >> cur && cur != '\n') {
        for (int i = 0; i < 6; ++i) {
            if (sym[i] == cur) {
                ++cnt[i];
                break;
            }
        }
    }
    int ans = 0;
    int last = 0;
    for (int i = 0; i < 6; ++i) {
        ans += cnt[i] * 6;
        if (cnt[i] > 0) {
            ans -= i - last;
            last = i;
        }
    }
    cout << ans << '\n';
}
