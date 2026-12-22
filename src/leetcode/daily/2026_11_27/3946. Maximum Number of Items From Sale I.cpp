#include <vector>
#include <iostream>
#include <string>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <map>
#include <queue>
#include <algorithm>
#include <climits>
#include <cmath>
#include <tuple>
#include <functional>

using namespace std;

/*
    LC 3360 - Stone Removal Game
    https://leetcode.com/problems/stone-removal-game/
    @status: self
    @time: 1
    @created: 2026-12-01 13:31

    Alice and Bob are playing a game where they take turns removing stones from a pile, with Alice going first.

    - Alice starts by removing exactly 10 stones on her first turn.
    - For each subsequent turn, each player removes exactly 1 fewer stone than the previous opponent.

    The player who cannot make a move loses the game.

    Given a positive integer n, return true if Alice wins the game and false otherwise.

    Example 1:

    Input: n = 12
    Output: true
    Explanation:
    - Alice removes 10 stones on her first turn, leaving 2 stones for Bob.
    - Bob cannot remove 9 stones, so Alice wins.

    Example 2:

    Input: n = 1
    Output: false
    Explanation:
    - Alice cannot remove 10 stones, so Alice loses.

    Constraints:

    - 1 <= n <= 50
*/
/*
    Best solution: simulate the (at most 10) turns, or the equivalent closed form

    Complexity:
        Time:  O(1) — the required stones go 10, 9, 8, ... so the game lasts at most 10 turns.
        Space: O(1).

    Approach (detail):
        1. Turn t removes 10 - t stones (Alice t = 0, Bob t = 1, ...), so the total after t turns is fixed.
        2. The first player who cannot remove the required number of stones loses.
        3. Simulate while the pile can pay the next turn and flip the winner each time; with n <= 50 the loop
           ends within 10 iterations.
*/
/*
    Your solution: accumulate removed stones S while S <= n, flipping win each turn

    Complexity:
        Time:  O(1) — at most 11 iterations (K goes 10 -> 0 before S exceeds n <= 50).
        Space: O(1).

    Approach:
        1. K = stones required this turn (starts at 10), S = stones already taken, win starts true.
        2. While S <= n: S += K, --K, win = !win.
        3. When S > n the player who was to move cannot pay; win now says whether Alice wins.

    Verdict: MATCHES BEST — O(1) simulation. Both official examples PASS in the file's harness.
        (File name says LC 3946 but the code solves LC 3360; filename kept.)
*/
class Solution {
    public:
        bool canAliceWin(int n) {
            // A: 10, B: 9, A: 8, B: 7, A: 6, B: 5, A: 4, B: 3, A: 2, B: 1
            int K = 10;
            int S = 0;
            bool win = true;
            while (S <= n){
                S += K;
                --K;
                win = !win;
            }
            return win;
        }
};

auto init = [](){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    return 'c';
}();

int main(){
    // test-lc:begin
    vector<pair<int, bool>> examples = {{12, true}, {1, false}};
    int passed = 0;
    for (size_t i = 0; i < examples.size(); ++i){
        Solution sol;
        int n = examples[i].first;
        bool expected = examples[i].second;
        bool got = sol.canAliceWin(n);
        if (got == expected){
            ++passed;
            cout << "Example " << i + 1 << ": PASS\n";
        }
        else {
            cout << "Example " << i + 1 << ": FAIL  got=" << (got ? "true" : "false")
                 << "  expected=" << (expected ? "true" : "false") << "\n";
        }
    }
    cout << passed << "/" << examples.size() << " passed\n";
    // test-lc:end
    return 0;
}
