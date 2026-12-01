// Task 7 - Poisoned Wine (Divide and Conquer)
// Each tester has 3 outcomes: no death / dies day 30 (tasted day 0) / dies day 35 (tasted day 5)
#include <bits/stdc++.h>
using namespace std;

enum Outcome { NONE = 0, DAY30 = 1, DAY35 = 2 };

struct Tester {
    vector<int> day0;  // barrels tasted on day 0 (death on day 30)
    vector<int> day5;  // barrels tasted on day 5 (death on day 35)
};

struct Range { int lo, hi; };  // half-open [lo, hi)

// Divide step: split [lo, hi) into 3 parts (digit 0, 1, 2)
static array<Range, 3> splitRange(int lo, int hi) {
    int third = (int)ceil((hi - lo) / 3.0);
    int b = min(lo + third, hi);
    int c = min(lo + 2 * third, hi);
    return {{{lo, b}, {b, c}, {c, hi}}};
}

struct WineDesign {
    bool possible = false;
    int barrels = 0, testers = 0;
    vector<Tester> schedule;
};

// Decoder: narrow the range using tester k's outcome at each level
// now i have the array of when the tester k died but what did he drank ? 
// now by this indecies that i have form the testers i can know now the range of barrel that is already the damged barel in 
static int decodeBarrel(const WineDesign& d, const vector<int>& outcomes) {
    int lo = 0, hi = d.barrels;
    for (int k = 0; k < d.testers && hi - lo > 1; k++) {
        Range r = splitRange(lo, hi)[outcomes[k]];
        lo = r.lo;
        hi = r.hi;
    }
    return lo;
}

// Conquer: recursively assign tester k to separate the three parts of [lo, hi)
static void assignTesters(WineDesign& d, int lo, int hi, int k) {
    if (hi - lo <= 1) return;  // base case: barrel identified
    auto parts = splitRange(lo, hi);
    for (int i = parts[1].lo; i < parts[1].hi; i++) d.schedule[k].day0.push_back(i);
    for (int i = parts[2].lo; i < parts[2].hi; i++) d.schedule[k].day5.push_back(i);
    for (auto& p : parts) assignTesters(d, p.lo, p.hi, k + 1);
}

WineDesign designWineTests(int testers, int barrels = 1000) {
    WineDesign d;
    d.barrels = barrels;
    d.testers = testers;

    if (llround(pow(3, testers)) < barrels)
        return d; // 3^testers outcomes < barrels -> impossible
    
    // tests is possible
    d.possible = true;
    // make vector of testers with the number of testers
    d.schedule.assign(testers, Tester{});
    assignTesters(d, 0, barrels, 0);
    return d;
}

// Simulate the king's experiment when `poisoned` is the bad barrel
// try to find if the posinted barrel is inside this tester or not
// we will have a vector of testers that will be sended to me telling me if this person dies on day 30 or 35 or don't die at all
static vector<int> simulate(const WineDesign& d, int poisoned) {
    vector<int> out(d.testers, NONE);
    for (int k = 0; k < d.testers; k++) {
        const auto& t = d.schedule[k];
        if (find(t.day0.begin(), t.day0.end(), poisoned) != t.day0.end()) out[k] = DAY30;
        else if (find(t.day5.begin(), t.day5.end(), poisoned) != t.day5.end()) out[k] = DAY35;
    }
    return out;
}

static const char* outcomeName(int o) {
    return o == NONE ? "survived" : o == DAY30 ? "died day 30" : "died day 35";
}

// Run one test: poison barrel `poisoned`, show what happens, decode it
static bool runTest(const WineDesign& d, int poisoned) {
    vector<int> outcomes = simulate(d, poisoned);
    int found = decodeBarrel(d, outcomes);

    cout << "Poisoned barrel (secret): " << poisoned << "\n";
    for (int k = 0; k < d.testers; k++)
        cout << "  tester " << k << ": " << outcomeName(outcomes[k]) << "\n";
    cout << "Decoder says the poisoned barrel is: " << found
         << (found == poisoned ? "  -> CORRECT" : "  -> WRONG") << "\n\n";
    return found == poisoned;
}

int main() {
    // Test cases for the report: 8 testers, different poisoned barrels
    WineDesign d = designWineTests(8);
    cout << "=== 8 testers, 1000 barrels: possible = " << d.possible << " ===\n\n";
    for (int poisoned : {0, 400, 777, 999}) runTest(d, poisoned);

    // Check every barrel, for 10 / 8 / 7 / 6 testers
    for (int testers : {10, 8, 7, 6}) {
        WineDesign dd = designWineTests(testers);
        cout << testers << " testers: " << (dd.possible ? "possible" : "NOT possible");
        if (dd.possible) {
            bool ok = true;
            for (int p = 0; p < dd.barrels && ok; p++)
                ok = (decodeBarrel(dd, simulate(dd, p)) == p);
            cout << " | all 1000 barrels decoded correctly: " << (ok ? "yes" : "NO");
        }
        cout << "\n";
    }
    return 0;
}
