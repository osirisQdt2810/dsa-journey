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
    LC 2124 - Check if All A's Appears Before All B's
    https://leetcode.com/problems/check-if-all-as-appears-before-all-bs/
    @status: self
    @created: 2026-11-25 14:57

    Given a string s consisting of only the characters 'a' and 'b', return true if every 'a' appears before every 'b' in the string. Otherwise, return false.

    Example 1:

    Input: s = "aaabbb"
    Output: true
    Explanation:
    The 'a's are at indices 0, 1, and 2, while the 'b's are at indices 3, 4, and 5.
    Hence, every 'a' appears before every 'b' and we return true.

    Example 2:

    Input: s = "abab"
    Output: false
    Explanation:
    There is an 'a' at index 2 and a 'b' at index 1.
    Hence, not every 'a' appears before every 'b' and we return false.

    Example 3:

    Input: s = "bbb"
    Output: true
    Explanation:
    There are no 'a's, hence, every 'a' appears before every 'b' and we return true.

    Constraints:

    - 1 <= s.length <= 100
    - s[i] is either 'a' or 'b'.
*/
/*
    Best solution: single scan remembering whether a 'b' was seen

    Complexity:
        Time:  O(n) — one pass.
        Space: O(1) — one boolean.

    Approach (detail):
        1. The string is valid iff there is no 'a' after any 'b' (no "ba" pair).
        2. Scan left to right, set b_appear once a 'b' is met.
        3. An 'a' met while b_appear is set breaks the rule -> false; otherwise true.
*/
/*
    Your solution: single scan with a b_appear flag

    Complexity:
        Time:  O(n).
        Space: O(1).

    Approach:
        1. b_appear |= (c == 'b') for every character.
        2. If c == 'a' and b_appear -> return false.
        3. Finished the scan -> return true.

    Verdict: MATCHES BEST — the optimal one-pass scan. Checked by reading, not executed.
        (File name says LC 3411 but the code solves LC 2124; filename kept.)
*/
class Solution {
    public:
        bool checkString(string s) {
            bool b_appear = false;
            for (char c : s){
                b_appear |= (c == 'b');
                if (c == 'a' && b_appear) return false;
            }
            return true;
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
    // test-lc:end
    return 0;
}
