// Task 7 - Poisoned Wine, binary version(initial version) (Divide and Conquer)
// Each tester has 2 outcomes: survives (0) or dies (1). All tasting is on day 0.
#include <bits/stdc++.h>
using namespace std;

struct Range { int lo, hi; };  // half-open [lo, hi)

struct WineDesign {
    bool possible = false;
    int barrels = 0, testers = 0;
    vector<vector<int>> schedule;  // schedule[k] = barrels tester k drinks
};

// Divide: cut [lo, hi) into 2 halves. Piece 0 = not tasted, piece 1 = tasted.
static array<Range, 2> splitRange(int lo, int hi) {
    int half = (int)ceil((hi - lo) / 2.0);
    int mid = min(lo + half, hi);
    return {{{lo, mid}, {mid, hi}}};
}

//  tester k separates the two halves, then each half is solved with tester k+1
static void assignTesters(WineDesign& d, int lo, int hi, int k) {
    if (hi - lo <= 1) return;  // base case: one barrel left
    auto parts = splitRange(lo, hi);
    for (int i = parts[1].lo; i < parts[1].hi; i++) d.schedule[k].push_back(i);
    for (auto& p : parts) assignTesters(d, p.lo, p.hi, k + 1);
}

// design the test (check whether the number of tester with respect to the number of barrels is suitable or not)
WineDesign designWineTests(int testers, int barrels = 1000) {
    WineDesign d;
    d.barrels = barrels;
    d.testers = testers;
    if (llround(pow(2, testers)) < barrels) return d;  // 2^testers < barrels -> impossible
    d.possible = true;
    d.schedule.assign(testers, {});
    assignTesters(d, 0, barrels, 0);
    return d;
}

// Decoder (recursive): the outcome of tester k picks one half
static int findPoisoned(const vector<int>& outcomes, int lo, int hi, int k) {
    if (hi - lo <= 1) return lo;
    Range r = splitRange(lo, hi)[outcomes[k]];
    return findPoisoned(outcomes, r.lo, r.hi, k + 1);
}

// Simulate: 1 = tester died, 0 = survived
static vector<int> simulate(const WineDesign& d, int poisoned) {
    vector<int> out(d.testers, 0);
    for (int k = 0; k < d.testers; k++) {
        const auto& t = d.schedule[k];
        if (find(t.begin(), t.end(), poisoned) != t.end()) out[k] = 1;
    }
    return out;
}

static bool runTest(const WineDesign& d, int poisoned) {
    vector<int> out = simulate(d, poisoned);
    int found = findPoisoned(out, 0, d.barrels, 0);
    cout << "Poisoned barrel (secret): " << poisoned << "\n";
    for (int k = 0; k < d.testers; k++)
        cout << "  tester " << k << ": " << (out[k] ? "died" : "survived") << "\n";
    cout << "Decoder says the poisoned barrel is: " << found
         << (found == poisoned ? "  -> CORRECT" : "  -> WRONG") << "\n\n";
    return found == poisoned;
}

int main() {
    WineDesign d = designWineTests(10);
    cout << "=== 10 testers, 1000 barrels: possible = " << d.possible << " ===\n\n";
    for (int poisoned : {0, 400, 777, 999}) runTest(d, poisoned);

    for (int testers : {10, 9, 8}) {
        WineDesign dd = designWineTests(testers);
        cout << testers << " testers: " << (dd.possible ? "possible" : "NOT possible");
        if (dd.possible) {
            bool ok = true;
            for (int p = 0; p < dd.barrels && ok; p++)
                ok = (findPoisoned(simulate(dd, p), 0, dd.barrels, 0) == p);
            cout << " | all 1000 barrels decoded correctly: " << (ok ? "yes" : "NO");
        }
        cout << "\n";
    }
    return 0;
}
