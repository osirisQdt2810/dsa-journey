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
    LC 3411 - Maximum Subarray With Equal Products
    https://leetcode.com/problems/maximum-subarray-with-equal-products/
    @status: hint
    @created: 2026-11-25 15:30

    You are given an array of positive integers nums.

    An array arr is called product equivalent if prod(arr) == lcm(arr) * gcd(arr), where:

    - prod(arr) is the product of all elements of arr.
    - gcd(arr) is the GCD of all elements of arr.
    - lcm(arr) is the LCM of all elements of arr.

    Return the length of the longest product equivalent subarray of nums.

    Example 1:

    Input: nums = [1,2,1,2,1,1,1]
    Output: 5
    Explanation:
    The longest product equivalent subarray is [1, 2, 1, 1, 1], where prod([1, 2, 1, 1, 1]) = 2, gcd([1, 2, 1, 1, 1]) = 1, and lcm([1, 2, 1, 1, 1]) = 2.

    Example 2:

    Input: nums = [2,3,4,5,6]
    Output: 3
    Explanation:
    The longest product equivalent subarray is [3, 4, 5].

    Example 3:

    Input: nums = [1,2,3,1,4,5,1]
    Output: 5

    Constraints:

    - 2 <= nums.length <= 100
    - 1 <= nums[i] <= 10
*/
/*
    Best solution: enumerate subarrays with running product / gcd / lcm (n <= 100, nums[i] <= 10)

    Complexity:
        Time:  O(n^2 log C) — every start i extends j once, one gcd per step (can stop early once prod > 25200).
        Space: O(1) — three running values.

    Approach (detail):
        1. For each start i keep prod, g = gcd and l = lcm of nums[i..j].
        2. Extending to j+1 multiplies prod by nums[j+1], gcd/lcm are updated with one gcd call.
        3. Since nums <= 10, lcm <= 2520 and gcd <= 10, so prod == g * l can only hold while prod <= 25200;
           that bound keeps every value tiny (no overflow), and lets the inner loop break early.
        4. Answer = longest j - i + 1 with prod == g * l (a single element always qualifies).
*/
/*
    Your solution: brute force over all subarrays with running prod / gcd / lcm

    Complexity:
        Time:  O(n^2 log C) — two nested loops plus one gcd per step.
        Space: O(1).

    Approach:
        1. For every i start prod = gcd = lcm = nums[i].
        2. For j > i update prod, gcd (_gcd) and lcm (_lcm), all reduced % M.
        3. If prod == gcd * lcm record res = max(res, j - i + 1).

    Verdict: MATCHES BEST — same enumeration; the % M is harmless because lcm <= 2520 and gcd <= 10 never reach M,
        and no early break only costs a constant at n <= 100. Checked by reading, not executed.
*/
class Solution {
    public:
        int maxLength(vector<int>& nums) {
            using ll = long long;
            int n = nums.size();
            int res = 1;
            auto _gcd = [&](ll a, ll b){
                // cout << "a= " << a << " b=" << b << "\n";
                while (b){
                    ll r = b;
                    b = a % b;
                    a = r;
                }
                // cout << "gcd=" << a << "\n";
                return a;
            };

            auto _lcm = [&](ll a, ll b){
                return 1LL * a * b / _gcd(a, b);
            };

            int M = 1e9 + 7;

            for (int i = 0; i < n; ++i){
                ll prod = nums[i];
                ll gcd = nums[i];
                ll lcm = nums[i];
                for (int j = i+1; j < n; ++j){
                    prod = (prod * nums[j]) % M;
                    gcd = _gcd(gcd, nums[j]) % M;
                    lcm = _lcm(lcm, nums[j]) % M;
                    // lcm = 1;
                    if (prod == gcd * lcm){
                        res = max(res, j-i+1);
                    }
                }
            }
            return res;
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
