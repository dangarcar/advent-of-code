#include "../../AOC.h"

enum class ops_t: int {
    OCT=0, SWITCH, BKSP, MUL, DIV, APP
};

struct Key {
    ops_t op;
    int a,b;
};

int octalRep(int n) {
    int ans = 0;
    while(n > 0) {
        ans = ans*10 + n%8;
        n /= 8;
    }
    return ans;
}

int changeDigit(int n, int a, int b) {
    int ans = 0;
    while(n > 0) {
        ans = n%10==a? b : n%10;
        n /= 10;
    }
    return ans;
}

int applyKey(Key k, int n) {
    switch(k.op) {
    case ops_t::OCT:
        n = octalRep(n);
    break;
    case ops_t::BKSP:
        n = n / 10;
    break;
    case ops_t::MUL:
        n = n * k.a;
    break;
    case ops_t::DIV:
        n = n / k.a;
    break;
    case ops_t::SWITCH:
        n = changeDigit(n, k.a, k.b);
    break;
    default:
        n = n*10 + k.a;
    }

    return n;
}

constexpr int MOD = 10000;
vector<Key> keys;
bitset<MOD> visited(false);

void dfs(int u) {
    visited[u] = true;

    for(Key k: keys) {
        int v = applyKey(k, u);
        if(v < MOD && !visited[v])
            dfs(v);
    }
}

signed main(signed argc, char* argv[]) {
    AoCTimer timer(argc, argv);

    string buf;
    while(cin >> buf) {
        buf = string(buf.begin()+1, buf.end()-1);
        if(buf == "oct")
            keys.push_back({ops_t::OCT});
        else if(buf == "bksp")
            keys.push_back({ops_t::BKSP});
        else if(buf[0] == '*')
            keys.push_back({ops_t::MUL, buf[1]-'0'});
        else if(buf[0] == '/')
            keys.push_back({ops_t::DIV, buf[1]-'0'});
        else if(buf[1] == '-')
            keys.push_back({ops_t::SWITCH, buf[0]-'0', buf[3]-'0'});
        else
            keys.push_back({ops_t::APP, buf[0]-'0'});
    }

    dfs(0);

    int ans = 0;
    for(int i=0; i<MOD; ++i) {
        if(visited[i]) {
            ans += i;
        }
    }

    cout << "Part 2 answer: " << ans << '\n';

    return 0;
}