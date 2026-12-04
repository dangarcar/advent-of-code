#include "../../AOC.h"

signed main(signed argc, char* argv[]) {
    AoCTimer timer(argc, argv);
    
    string s, buf;
    while(cin >> buf)
        s += buf;
    
    int n = s.size();
    int ans = -1;
    for(int l=1; l<=n; ++l) {
        for(int j=0; j<l; ++j) {
            char c = '.';
            for(int i=0; i*l+j<n; ++i) {
                if(s[i*l+j] == '?')
                    continue;

                if(c != '.' && c != s[i*l+j])
                    goto exitF;
                else
                    c = s[i*l+j];
            }
        }

        ans = l;
        break;
exitF:
        ans = -1;
    }

    cout << "Part 2 answer: " << ans << '\n';

    return 0;
}