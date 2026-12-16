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
    @time: 16
    @created: 2026-11-26 11:07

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
    Best solution: direct simulation of at most 10 moves (or closed form)

    Complexity:
        Time:  O(1) — the move sizes 10, 9, ..., 1 total 55 > 50, so at most 10 turns happen.
        Space: O(1) — two integers.

    Approach (detail):
        1. Turn t (0-based) removes 10 - t stones; Alice plays even t, Bob odd t.
        2. Keep the number of stones left; a player who must remove more than what is left loses.
        3. Walk the turns while stones remain enough; the player who fails to move is the loser.
        4. Because n <= 50 the loop is bounded by 10 iterations, so it is effectively constant.
*/
/*
    Your solution: simulation on the cumulative removed amount S

    Complexity:
        Time:  O(1) — at most 10 iterations (S reaches 55 > 50 after K goes 10..1).
        Space: O(1) — K, S and win.

    Approach:
        1. K is the stones the current player must remove (starts at 10), S the total removed so far.
        2. While S <= n (the current player can still pay K: n - S >= K is checked next iteration via S += K),
           add K to S, decrease K and flip win (win starts true, so the first flip makes it false).
        3. After the loop, win says whether Alice is the one who made the last legal move.

    Verdict: MATCHES BEST
        Checked by hand on both examples (n=12 -> true, n=1 -> false) and the edges n=10 -> true, n=19 -> false;
        the test main passes both examples.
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
