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
#include <stack>

using namespace std;

/*
    LC 2104 - Sum of Subarray Ranges
    https://leetcode.com/problems/sum-of-subarray-ranges/
    @status: self
    @time: 79
    @created: 2026-12-22 13:54

    You are given an integer array nums. The range of a subarray of nums is the difference between the largest and smallest element in the subarray.

    Return the sum of all subarray ranges of nums.

    A subarray is a contiguous non-empty sequence of elements within an array.

    Example 1:

    Input: nums = [1,2,3]
    Output: 4
    Explanation: The 6 subarrays of nums are the following:
    [1], range = largest - smallest = 1 - 1 = 0
    [2], range = 2 - 2 = 0
    [3], range = 3 - 3 = 0
    [1,2], range = 2 - 1 = 1
    [2,3], range = 3 - 2 = 1
    [1,2,3], range = 3 - 1 = 2
    So the sum of all ranges is 0 + 0 + 0 + 1 + 1 + 2 = 4.

    Example 2:

    Input: nums = [1,3,3]
    Output: 4
    Explanation: The 6 subarrays of nums are the following:
    [1], range = largest - smallest = 1 - 1 = 0
    [3], range = 3 - 3 = 0
    [3], range = 3 - 3 = 0
    [1,3], range = 3 - 1 = 2
    [3,3], range = 3 - 3 = 0
    [1,3,3], range = 3 - 1 = 2
    So the sum of all ranges is 0 + 0 + 0 + 2 + 0 + 2 = 4.

    Example 3:

    Input: nums = [4,-2,-3,4,1]
    Output: 59
    Explanation: The sum of all subarray ranges of nums is 59.

    Constraints:

    - 1 <= nums.length <= 1000
    - -10^9 <= nums[i] <= 10^9

    Follow-up: Could you find a solution with O(n) time complexity?
*/
/*
    Best solution: monotonic stacks — contribution of each element as maximum / minimum

    Complexity:
        Time:  O(n) — every index is pushed and popped once per stack.
        Space: O(n) — the stacks.

    Approach (detail):
        1. Answer = sum of max over all subarrays - sum of min over all subarrays.
        2. For the sum of max: let f(i) = sum of max over subarrays ending at i.
        3. Keep a stack of decreasing values; popping the elements <= nums[i] removes their contribution and
           nums[i] takes over the range back to the new stack top, so f(i) = f(prev greater) + nums[i] * (i - prev).
        4. Sum f(i) over i; do the same with the comparison reversed for minima and subtract.
*/
/*
    Your solution: two monotonic stacks keeping the running "sum of max / min of subarrays ending at i"

    Complexity:
        Time:  O(n).
        Space: O(n).

    Approach:
        1. st1 holds (index, nums[index] * span) with non-increasing values; sum_max is the sum of the spans' contributions.
        2. For each i pop while nums[top] <= nums[i], subtracting their contribution from sum_max.
        3. xi = nums[i] * (i - index of new top, or -1); sum_max += xi; total_max += sum_max; push (i, xi).
        4. st2 does the same with >= for minima (sum_min, total_min).
        5. Return total_max - total_min (long long).

    Verdict: MATCHES BEST — O(n) monotonic stack. Checked by reading, not executed.
*/
class Solution {
    public:
        long long subArrayRanges(vector<int>& nums) {
            using ll = long long;
            using index = int;
            using lli = pair<index, ll>;

            int n = nums.size();

            ll total_max = 0;
            ll sum_max = 0;
            stack<lli> st1;
            for (int i = 0; i < n; ++i){
                while (!st1.empty() && nums[st1.top().first] <= nums[i]){
                    sum_max -= st1.top().second;
                    st1.pop();
                }
                ll xi = 1LL * nums[i] * (i - (st1.empty() ? -1 : st1.top().first));
                sum_max += xi;
                total_max += sum_max;
                st1.push({i, xi});
            }

            ll total_min = 0;
            ll sum_min = 0;
            stack<lli> st2;
            for (int i = 0; i < n; ++i){
                while (!st2.empty() && nums[st2.top().first] >= nums[i]){
                    sum_min -= st2.top().second;
                    st2.pop();
                }
                ll xi = 1LL * nums[i] * (i - (st2.empty() ? -1 : st2.top().first));
                sum_min += xi;
                total_min += sum_min;
                st2.push({i, xi});
            }

            return total_max - total_min;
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
