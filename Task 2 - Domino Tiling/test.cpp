
#include <iostream>
#include <vector>
#include <utility>
#include <cstdlib>
#include "DominoTiling.h"

using namespace std;

// Check if the returned domino placements are valid
bool validateTiling(
    int n,
    pair<int, int> missing1,
    pair<int, int> missing2,
    const vector<Domino>& dominoes
) {
    vector<vector<bool>> covered(
        n, vector<bool>(n, false)
    );

    // Mark missing squares
    covered[missing1.first][missing1.second] = true;
    covered[missing2.first][missing2.second] = true;

    for (const Domino& d : dominoes) {

        int r1 = d.first.first;
        int c1 = d.first.second;

        int r2 = d.second.first;
        int c2 = d.second.second;

        // Check boundaries
        if (r1 < 0 || r1 >= n ||
            c1 < 0 || c1 >= n ||
            r2 < 0 || r2 >= n ||
            c2 < 0 || c2 >= n) {
            return false;
        }

        // Check that cells are adjacent
        int distance =
            abs(r1 - r2) + abs(c1 - c2);

        if (distance != 1)
            return false;

        // Check that cells are not already covered
        if (covered[r1][c1] || covered[r2][c2])
            return false;

        // Mark cells as covered
        covered[r1][c1] = true;
        covered[r2][c2] = true;
    }

    // Check that every square is covered
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (!covered[i][j])
                return false;
        }
    }

    return true;
}

// Run one test case
void runTest(
    int testNumber,
    int n,
    pair<int, int> missing1,
    pair<int, int> missing2,
    bool expected
) {
    auto result = tileDominoes(n, missing1, missing2);

    bool actual = result.first;

    bool passed = (actual == expected);

    // If tiling is possible, validate the placements
    if (passed && actual) {
        passed = validateTiling(
            n, missing1, missing2, result.second
        );
    }

    // If tiling is impossible, no partial placements should remain
    if (passed && !actual) {
        passed = result.second.empty();
    }

    cout << "Test Case " << testNumber << ": ";

    if (passed)
        cout << "PASS";
    else
        cout << "FAIL";

    cout << "\n";

    cout << "Expected: "
         << (expected ? "Possible" : "Impossible") << "\n";

    cout << "Actual: "
         << (actual ? "Possible" : "Impossible") << "\n";

    if (actual) {
        cout << "Number of dominoes: "
             << result.second.size() << "\n";
    }

    cout << "-----------------------------\n";
}

int main() {

    cout << "DOMINO TILING TESTING\n";
    cout << "=============================\n";

    // Test 1: Valid 4x4 board
    runTest(1, 4, {0, 0}, {0, 1}, true);

    // Test 2: 2x2 board with diagonal missing squares
    runTest(2, 2, {0, 0}, {1, 1}, false);

    // Test 3: Odd board size
    runTest(3, 3, {0, 0}, {0, 1}, false);

    // Test 4: Missing squares have the same color
    runTest(4, 4, {0, 0}, {0, 2}, false);

    // Test 5: Same missing square entered twice
    runTest(5, 4, {1, 1}, {1, 1}, false);

    // Test 6: Coordinate outside the board
    runTest(6, 4, {0, 0}, {4, 1}, false);

    // Test 7: Board size below minimum
    runTest(7, 1, {0, 0}, {0, 0}, false);

    // Test 8: Board size above maximum
    runTest(8, 9, {0, 0}, {0, 1}, false);

    cout << "Testing completed!\n";

    return 0;
}

