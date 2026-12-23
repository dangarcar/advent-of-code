#include "../../AOC.h"



signed main(signed argc, char* argv[]) {
    string buf;
    while(getline(cin, buf)) {
        cout << stol(buf.substr(0, buf.find('-'))) << '\n';
    }
}