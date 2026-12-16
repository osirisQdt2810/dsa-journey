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
#include <tuple>
#include <functional>

using namespace std;

/*
    LC 3732 - Maximum Product of Three Elements After One Replacement
    https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/
    @status: self
    @created: 2026-12-14 14:41

    You are given an integer array nums.

    You must replace exactly one element in the array with any integer value in the range [-10^5, 10^5] (inclusive).

    After performing this single replacement, determine the maximum possible product of any three elements at distinct indices from the modified array.

    Return an integer denoting the maximum product achievable.

    Example 1:

    Input: nums = [-5,7,0]
    Output: 3500000
    Explanation:
    Replacing 0 with -10^5 gives the array [-5, 7, -10^5], which has a product (-5) * 7 * (-10^5) = 3500000. The maximum product is 3500000.

    Example 2:

    Input: nums = [-4,-2,-1,-3]
    Output: 1200000
    Explanation:
    Two ways to achieve the maximum product include:
    - [-4, -2, -3] → replace -2 with 10^5 → product = (-4) * 10^5 * (-3) = 1200000.
    - [-4, -1, -3] → replace -1 with 10^5 → product = (-4) * 10^5 * (-3) = 1200000.
    The maximum product is 1200000.

    Example 3:

    Input: nums = [0,10,0]
    Output: 0
    Explanation:
    There is no way to replace an element with another integer and not have a 0 in the array. Hence, the product of all three elements will always be 0, and the maximum product is 0.

    Constraints:

    - 3 <= nums.length <= 10^5
    - -10^5 <= nums[i] <= 10^5
*/
/*
    Best solution: two largest absolute values times 1e5

    Complexity:
        Time:  O(n) — one scan.
        Space: O(1).

    Approach (detail):
        1. One element is replaced by any value in [-1e5, 1e5]; the replaced element can fix the sign of the product.
        2. So the best product is |a| * |b| * 1e5 for the two other elements a, b, with the sign made positive.
        3. |a| * |b| is maximised by the two largest absolute values (n >= 3 guarantees a third slot to replace).
        4. Return max_abs * second_max_abs * 100000 in 64-bit.
*/
/*
    Your solution: track max and second max of |nums[i]|, multiply by 1e5

    Complexity:
        Time:  O(n).
        Space: O(1).

    Approach:
        1. Replace each num by abs(num); maintain max_abs and sec_max_abs.
        2. Return 1LL * max_abs * sec_max_abs * 1e5 (a double multiply, exact up to 1e15 < 2^53).

    Verdict: MATCHES BEST — the documented optimum; correctness argued by hand, not run in this session.
*/
class Solution {
    public:
        long long maxProduct(vector<int>& nums) {
            int max_abs = INT_MIN;
            int sec_max_abs = INT_MIN;
            for (auto& num : nums){
                num = abs(num);
                if (max_abs < num){
                    int tmp = max_abs;
                    max_abs = num;
                    sec_max_abs = tmp;
                }
                else {
                    sec_max_abs = max(sec_max_abs, num);
                }
            }
            return 1LL * max_abs * sec_max_abs * 1e5;
        }
};

auto init = [](){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    return 'c';
}();

int main(){
    return 0;
}
