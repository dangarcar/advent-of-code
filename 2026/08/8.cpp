#include "../../AOC.h"

int tri(int n) {
    return (n*(n+1LL)) / 2LL;
}

int search(int e, int sl) {    
    if(e < sl)
        return e;
    
    int l=0, r=1e8; //Triangulars are O(n²)
    while(l + 1 < r) {
        int m = (l+r)/2;
        if(tri(m) <= e-sl)
            l = m;
        else
            r = m;
    }
    int i = 2LL*l - (e-sl-tri(l));
    return search(i, sl);
}


signed main(signed argc, char* argv[]) {
    AoCTimer timer(argc, argv);
    
    string buf, seed;
    cin >> buf >> seed;
    
    int start, len;
    cin >> buf >> buf >> start;
    start--;
    cin >> buf >> buf >> len;

    int sl = seed.size();
    string p1, p2;
    for(int i=0; i<len; ++i) {
        p1.push_back(seed[search(start+i, sl)]);
        p2.push_back(seed[search(1e15+start+i, sl)]);
    }

    cout << "Part 1 answer: " << p1 << '\n';
    cout << "Part 2 answer: " << p2 << '\n';

    return 0;
}
