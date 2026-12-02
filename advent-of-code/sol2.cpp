#include <fstream>
#include <iostream>


using namespace std;


int main() {
    ifstream f("input2.txt");
    char sym[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
    int i = 0;
    char cur;
    while (f >> cur && cur != '\n') {
        do {
            ++i;
        } while(sym[i % 6] != cur);
    }
    cout << i << '\n';
}
