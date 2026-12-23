#include "../../AOC.h"

unordered_map<string, int> table;
vector<vector<float>> A;
int id = 0;


std::vector<pair<float,float>> solveGJ(std::vector<std::vector<float>>& A) {
    int rows = static_cast<int>(A.size());
    int cols = static_cast<int>(A[0].size());
    int num_vars = cols - 2;

    const float EPS = 1e-9;
    int pivot_row = 0;
    std::vector<int> pivot_col_for_row(rows, -1);

    for(int col = 0; col < num_vars && pivot_row < rows; ++col) {
        // Partial pivoting: pick the row with the largest absolute value in this column
        int sel = pivot_row;
        for(int r = pivot_row + 1; r < rows; ++r) {
            if(fabs(A[r][col]) > fabs(A[sel][col])) {
                sel = r;
            }
        }

        // Skip column if all remaining entries are effectively zero
        if(fabs(A[sel][col]) < EPS)
            continue;

        swap(A[pivot_row], A[sel]);
        pivot_col_for_row[pivot_row] = col;

        // Normalize the pivot row so the pivot element becomes 1.0
        float piv = A[pivot_row][col];
        for(int c = col; c < cols; ++c) {
            A[pivot_row][c] /= piv;
        }

        // Eliminate this column in all other rows (above and below)
        for(int r = 0; r < rows; ++r) {
            if (r == pivot_row) continue;

            float factor = A[r][col];
            if(fabs(factor) < EPS) 
                continue;

            for(int c = col; c < cols; ++c)
                A[r][c] -= factor * A[pivot_row][c];
        }

        ++pivot_row;
    }


    std::vector<pair<float,float>> solution(num_vars);
    for (int r = 0; r < pivot_row; ++r) {
        int c = pivot_col_for_row[r];
        if (c != -1) {
            solution[c].first = A[r][num_vars];
            solution[c].second = A[r][num_vars+1];
        }
    }

    return solution;
}


int addToTable(const string& s) {
    if(table.contains(s))
        return table[s];
    else
        return table[s] = id++;
}

void getInput() {
    string buf;
    vector<int> bx,by;
    vector<vector<int>> m;
    while(cin >> buf) {
        int a, b, c;
        a = addToTable(buf);
        
        vector<int> eq(table.size()+2, 0);
        bx.push_back(0);
        by.push_back(0);

        cin >> buf >> buf;
        if(buf == "at") {
            cin >> bx.back();
            cin.ignore();
            cin >> by.back();

            eq[a] = 1;
        } else if(buf == "between") {
            cin >> buf;
            b = addToTable(buf);
            cin >> buf >> buf;
            c = addToTable(buf);

            eq[a] = 2;
            eq[b] = eq[c] = -1;
        } else {
            auto pos = buf.find(',');
            int x = stoll(buf.substr(0, pos)), y = stoll(buf.substr(pos+1));

            cin >> buf >> buf;
            b = addToTable(buf);

            eq[a] = 1;
            eq[b] = -1;
            bx.back() = x;
            by.back() = y;
        }

        m.push_back(eq);
    }

    A.assign(m.size(), vector<float>(table.size()+2, 0.0));

    for(int i=0; i<m.size(); ++i) {
        for(int j=0; j<min(table.size(), m[i].size()); ++j)
            A[i][j] = m[i][j];
        A[i][table.size()] = bx[i];
        A[i][table.size()+1] = by[i];
    }
}


signed main(signed argc, char* argv[]) {
    ios::sync_with_stdio(false);
    cin.tie(0);

    AoCTimer timer(argc, argv);

    getInput();

    auto sols = solveGJ(A);

    auto key1 = table["SHOVEL"];
    auto key2 = table["X"];
    cout << "Part 1 answer: " << sols[key1].first << ',' << sols[key1].second << '\n';
    cout << "Part 2 answer: " << sols[key2].first << ',' << sols[key2].second << '\n';

    return 0;
}
