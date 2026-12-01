#include "../../AOC.h"

signed main(signed argc, char* argv[]) {
    AoCTimer timer(argc, argv);

    int a;
    vector<int> v;
    while(cin >> a) {
        v.push_back(a);
    }

    unordered_map<int, int> m;
    for(int e: v)
        m[e]++;

    vector<pair<int,int>> ps;
    for(auto [k, v]: m)
        ps.push_back({v, k});

    sort(ps.begin(), ps.end());

    cout << "Part 2 answer: " << (ps[0].second*ps[1].second*ps[2].second) << '\n';

    return 0;
}