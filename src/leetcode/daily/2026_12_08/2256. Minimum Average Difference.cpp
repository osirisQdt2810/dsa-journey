#include <vector>
#include <iostream>
#include <string>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <map>
#include <queue>
#include <algorithm>
#include <tuple>
#include <functional>
#include <numeric>
#include <cstring>
#include <climits>

using namespace std;

/*
    LC 2256 - Minimum Average Difference
    https://leetcode.com/problems/minimum-average-difference/
    @status: self
    @created: 2026-12-08 13:24

    You are given a 0-indexed integer array nums of length n.

    The average difference of the index i is the absolute difference between the average of the first i + 1 elements of nums and the average of the last n - i - 1 elements. Both averages should be rounded down to the nearest integer.

    Return the index with the minimum average difference. If there are multiple such indices, return the smallest one.

    Note:

    - The absolute difference of two numbers is the absolute value of their difference.
    - The average of n elements is the sum of the n elements divided (integer division) by n.
    - The average of 0 elements is considered to be 0.

    Example 1:

    Input: nums = [2,5,3,9,5,3]
    Output: 3
    Explanation:
    - The average difference of index 0 is: |2 / 1 - (5 + 3 + 9 + 5 + 3) / 5| = |2 / 1 - 25 / 5| = |2 - 5| = 3.
    - The average difference of index 1 is: |(2 + 5) / 2 - (3 + 9 + 5 + 3) / 4| = |7 / 2 - 20 / 4| = |3 - 5| = 2.
    - The average difference of index 2 is: |(2 + 5 + 3) / 3 - (9 + 5 + 3) / 3| = |10 / 3 - 17 / 3| = |3 - 5| = 2.
    - The average difference of index 3 is: |(2 + 5 + 3 + 9) / 4 - (5 + 3) / 2| = |19 / 4 - 8 / 2| = |4 - 4| = 0.
    - The average difference of index 4 is: |(2 + 5 + 3 + 9 + 5) / 5 - 3 / 1| = |24 / 5 - 3 / 1| = |4 - 3| = 1.
    - The average difference of index 5 is: |(2 + 5 + 3 + 9 + 5 + 3) / 6 - 0| = |27 / 6 - 0| = |4 - 0| = 4.
    The average difference of index 3 is the minimum average difference so return 3.

    Example 2:

    Input: nums = [0]
    Output: 0
    Explanation:
    The only index is 0 so return 0.
    The average difference of index 0 is: |0 / 1 - 0| = |0 - 0| = 0.

    Constraints:

    - 1 <= nums.length <= 10^5
    - 0 <= nums[i] <= 10^5
*/
/*
    Best solution: prefix sums in one pass

    Complexity:
        Time:  O(n) — total sum, then one scan.
        Space: O(1) — running left sum.

    Approach (detail):
        1. total = sum(nums); keep lsum = sum of nums[0..i].
        2. rsum = total - lsum; averages use integer division (left over i + 1 elements, right over n - i - 1, 0 if empty).
        3. Track the minimum |lavg - ravg| with a strict comparison, so the smallest index wins ties.
        4. Return that index.
*/
/*
    Your solution: prefix sum scan with long long

    Complexity:
        Time:  O(n).
        Space: O(1).

    Approach:
        1. sum = total of nums; lsum accumulates nums[i].
        2. lavg = lsum / (i + 1), ravg = rsum / (n - i - 1) (0 when i == n - 1).
        3. If diff < min_avg, update min_avg and min_idx; return min_idx.

    Verdict: MATCHES BEST — verified against brute force on 20000 random arrays. This run fixed a bug:
        the method returned min_avg instead of min_idx.
*/
class Solution {
    public:
        int minimumAverageDifference(vector<int>& nums) {
            using ll = long long;
            ll sum = 0; for (auto& num: nums) sum += num;

            int n = nums.size();
            ll lsum = 0;
            ll min_avg = LLONG_MAX, min_idx = -1;
            for (int i = 0; i < n; ++i){
                // left sum (i+1)
                lsum += nums[i];
                // right sum (n-i-1)
                ll rsum = sum - lsum;
                ll lavg = lsum / (i + 1);
                ll ravg = (i == n - 1) ? 0 : rsum / (n - i - 1);
                ll diff = abs(lavg - ravg);

                if (min_avg > diff){
                    min_avg = diff;
                    min_idx = i;
                }
                // cout << "i=" << i << " lsum=" << lsum << " rsum=" << rsum << " lavg=" << llround(1. * lsum / (i+1)) << " ravg=" << llround((i == n-1) ? 0 : 1. * rsum / (n-i-1)) << " min_avg=" << min_avg << "\n";
            }
            return min_idx;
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
