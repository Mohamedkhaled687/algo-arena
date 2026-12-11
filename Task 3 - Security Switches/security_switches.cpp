/*    ================    Task3 Mariam Maged 2300670    ================ */
#include <iostream>
#include <vector>
#include <utility>
#include <stdexcept>
using namespace std;
/*    ===================    Two Helper Functions    =================== */

// Toggle the leftmost switch in the given group and restore all remaining switches to their original OFF state.
void single(int left, int k, vector<int>& out) {  // pass by ref so that every recursive call edits on the same vector not create a new one
    if (k == 0) return;           // define base case
    single(left+1, k-1, out);  // prepare  (decrease by 1)
    out.push_back(left);          // toggle target (conquer)
    single(left+1, k-1, out);  // restore
} // only records the toggle operation without actually changing the switch state. The actual state changes are applied later in main() and test.cpp.


// Turn OFF a group of k switches that are all ON.
void clearAll(int left, int k, vector<int>& out) {
    if (k== 0) return;                           // first base case
    if (k== 1) { out.push_back(left); return; }  // second base case
    clearAll(left+2, k-2, out);         // decrease by 2
    //To turn off the first switch, keep its immediate right neighbor ON and turn off all switches farther to its right.
    out.push_back(left);                   // conquer
    single(left+1, k-1, out);
}

pair<long long, vector<int>> turnOffSwitches(int n) {   // returns toggles and minimum moves
    // used pair to be able to return 2 values and long long as the number of moves increases exponentially
    if (n<0) throw invalid_argument("n must be nonnegative"); //Exception
    vector<int> toggles; // to store toggle steps

    clearAll(1, n, toggles);
    return {
        static_cast<long long>(toggles.size()), // explicit type conversion from size_t to long long
                                 move(toggles)  // Use move() to avoid unnecessary copying of the output vector.
                                                // This reduces actual execution time and memory consumption
                                                // without changing the overall asymptotic complexity.
    };
}
#ifndef TASK3_TEST
int main() {
    int n;
    if (!(cin>>n) || n<0) { cerr << "Invalid input\n"; return 1; }
    auto result = turnOffSwitches(n);
    cout << "n = "<<n<< "\nMinimum moves: " << result.first << "\nToggles:";

    for (int i : result.second) cout << ' ' << i;   // print toggle sequence
    cout << '\n';

    // Display the effect of each toggle on the switch states,
    // allowing the user to follow the solution step by step.
    vector<int> state(n, 1);
    cout << "Initial: "; for (int x : state) cout << x; cout << '\n';

    // Iterate through the toggle sequence, update the state of each
    // selected switch, and display the resulting state of all switches
    // after each move until all switches are OFF.
    for (int i : result.second) {
        state[i-1]^= 1;           // toggle switch
        cout << "Toggle " << i << ": "; for (int x : state) cout << x; cout << '\n';
    }
}
#endif
