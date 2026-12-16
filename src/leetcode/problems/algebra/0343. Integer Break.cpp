#include <unordered_map>
#include <set>
#include <vector>
#include <map>
#include <iostream>
#include <string>
#include <cmath>

using namespace std;

/*
    LC 343 - Integer Break
    https://leetcode.com/problems/integer-break/
    @status: self
    @created: 2026-12-09 14:07

    Given an integer n, break it into the sum of k positive integers, where k >= 2, and maximize the product of those integers.

    Return the maximum product you can get.

    Example 1:

    Input: n = 2
    Output: 1
    Explanation: 2 = 1 + 1, 1 × 1 = 1.

    Example 2:

    Input: n = 10
    Output: 36
    Explanation: 10 = 3 + 3 + 4, 3 × 3 × 4 = 36.

    Constraints:

    - 2 <= n <= 58
*/
/*
    Best solution: greedy — break n into 3s

    Complexity:
        Time:  O(1) — closed form (O(log n) for the power).
        Space: O(1).

    Approach (detail):
        1. n <= 3 is special because at least one break is mandatory: the answer is n - 1.
        2. For n > 3 the product is maximised by using as many 3s as possible (3^3 > 2^3 * ... , 3 * 3 > 2 * 2 * 2).
        3. n % 3 == 0: 3^(n/3); n % 3 == 1: 3^(n/3 - 1) * 4 (a 1 is wasted, 3 + 1 -> 2 + 2); n % 3 == 2: 3^(n/3) * 2.
*/
/*
    Your solution: closed form 3^x * y, with a (dead) comparison against 2^(n/2)

    Complexity:
        Time:  O(1) — pow / logf.
        Space: O(1).

    Approach:
        1. n <= 3 returns n - 1 (added during this commit run; the original returned 2 for n = 2 and 3 for n = 3).
        2. Otherwise x = number of 3s and y = remainder factor (1, 4 or 2) by n % 3.
        3. `two_or_three` compares 2^(n/2) against 3^x * y in log space; it is never true for n > 3,
           so the result is pow(3, x) * y.

    Verdict: MATCHES BEST — same greedy; the 2^(n/2) branch is unnecessary. Verified against an O(n^2) DP for
        n = 2..58 after the n <= 3 fix.
*/
class Solution {
    public:
        int integerBreak(int n) {
            if (n <= 3) return n - 1;    // must break at least once: 2 -> 1*1, 3 -> 1*2
            int x, y;
            if (n % 3 == 0){
                x = n / 3;
                y = 1;
            }
            else if (n % 3 == 1){
                x = n / 3 - 1;
                y = 4;
            }
            else {
                x = n / 3;
                y = 2;
            }
            bool two_or_three = (n / 2) * logf(2) - x * logf(3) > logf(y);
            return (two_or_three) ? pow(2, n/2) : pow(3, x) * y;
        }
};

auto init = []() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    return 'c';
}();