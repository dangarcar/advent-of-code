#include "../../AOC.h"

const char letters[] = {'r', 'o', 'y', 'g', 'b', 'v'};

#define IDX(c) (find(begin(letters), end(letters), c) - begin(letters))

signed main(signed argc, char* argv[]) {
    AoCTimer timer(argc, argv);

    string path; cin >> path;
    unordered_map<char, int> m;
    bitset<6> visited(true);
    
    for(auto c: path) {
        m[c]++;
        visited[IDX(c)] = false;
    }

    int curr = 0;
    int ans = 0;
    while(!visited.all()) {
        visited[curr] = true;
        ans += 6*(m[letters[curr]] - (int)(curr != 0));

        for(int di=5; di>=0; --di) {
            if(!visited[(curr + di) % 6]) {
                curr = (curr + di) % 6;
                ans += di;
                break;
            }
        }
    }

    cout << "Part 2 answer: " << ans << '\n';
}