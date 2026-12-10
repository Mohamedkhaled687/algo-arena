// EED461 - Task 5: King Arthur's Round Table
// Technique: Dynamic Programming (top-down: recursion + memoization)
//
// A state is (mask, last):
//   mask = set of knights already seated (one bit per knight)
//   last = knight sitting at the end of the row so far
// solve(mask, last) = "can the remaining knights be seated
//                      so that the circle closes at knight 0?"

#include <iostream>
#include <vector>
using namespace std;

int N;                          // number of knights
int FULL;                       // mask with all N bits set
vector<vector<bool>> F;         // F[a][b] = true if a and b are friends
vector<vector<int>> memo;       // -1 = not computed, 0 = false, 1 = true
vector<vector<int>> nextKnight; // knight chosen after `last` in this state

bool solve(int mask, int last) {
    if (mask == FULL) return F[last][0];

    int &res = memo[mask][last];
    if (res != -1) return res;

    for (int nxt = 0; nxt < N; ++nxt) {
        if (mask & (1 << nxt)) continue;   // already seated
        if (!F[last][nxt]) continue;       // enemies

        if (solve(mask | (1 << nxt), nxt)) {
            nextKnight[mask][last] = nxt;
            res = 1;
            return true;
        }
    }
    res = 0;
    return false;
}

vector<int> seatKnights(int n, const vector<vector<bool>>& friends) {
    N = n;
    F = friends;
    FULL = (1 << n) - 1;
    memo.assign(1 << n, vector<int>(n, -1));
    nextKnight.assign(1 << n, vector<int>(n, -1));

    solve(1, 0);                           // knight 0 is seated first

    vector<int> seating = {0};
    int mask = 1, last = 0;
    while (mask != FULL) {
        int nxt = nextKnight[mask][last];
        seating.push_back(nxt);
        mask |= (1 << nxt);
        last = nxt;
    }
    return seating;
}

// ---------------- Demo driver ----------------

void runTest(const string& name, int n, const vector<pair<int,int>>& enemies) {
    vector<vector<bool>> f(n, vector<bool>(n, true));
    for (int i = 0; i < n; ++i) f[i][i] = false;
    for (auto [a, b] : enemies) f[a][b] = f[b][a] = false;

    vector<int> s = seatKnights(n, f);

    cout << name << "\n";
    cout << "n = " << n << "\n";
    cout << "Enemies:";
    for (auto [a, b] : enemies) cout << " (" << a << "," << b << ")";
    cout << "\nSeating:";
    for (int k : s) cout << " " << k;
    cout << "\nCircle: ";
    for (int k : s) cout << k << " - ";
    cout << s[0] << "\n\n";
}

int main() {
    runTest("Test 1", 5, {{0, 4}, {1, 2}});
    runTest("Test 2", 6, {});
    runTest("Test 3", 8, {{0, 1}, {2, 3}, {4, 5}, {6, 7}, {0, 2}, {1, 3}});
    runTest("Test 4", 6, {{0, 1}, {0, 2}, {1, 2}, {3, 4}, {3, 5}, {4, 5}});
    return 0;
}
