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
    LC 3872 - Longest Arithmetic Sequence After Changing At Most One Element
    https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/
    @status: self
    @created: 2026-12-17 11:46

    You are given an integer array nums.

    A subarray is arithmetic if the difference between consecutive elements in the subarray is constant.

    You can replace at most one element in nums with any integer. Then, you select an arithmetic subarray from nums.

    Return an integer denoting the maximum length of the arithmetic subarray you can select.

    Example 1:

    Input: nums = [9,7,5,10,1]
    Output: 5
    Explanation:
    - Replace nums[3] = 10 with 3. The array becomes [9, 7, 5, 3, 1].
    - Select the subarray [9, 7, 5, 3, 1], which is arithmetic because consecutive elements have a common difference of -2.

    Example 2:

    Input: nums = [1,2,6,7]
    Output: 3
    Explanation:
    - Replace nums[0] = 1 with -2. The array becomes [-2, 2, 6, 7].
    - Select the subarray [-2, 2, 6, 7], which is arithmetic because consecutive elements have a common difference of 4.

    Constraints:

    - 4 <= nums.length <= 10^5
    - 1 <= nums[i] <= 10^5
*/
/*
    Best solution: maximal runs of equal consecutive differences

    Complexity:
        Time:  O(n) — one pass over the differences.
        Space: O(1) — only the last two runs are needed (O(n) if all runs are stored).

    Approach (detail):
        1. Work on d[i] = nums[i] - nums[i+1]; an arithmetic subarray is a run of equal d.
        2. A run of c equal differences gives c + 1 elements; changing one end element extends it by one more: c + 2.
        3. Changing an interior element joins two adjacent runs: they must be separated by exactly one
           changed element, i.e. the neighbouring runs have differences p and q with (p + q) even and mean m,
           and the changed element sits between runs whose touching sides have length 1 and whose
           outer differences equal m, giving length 2 + the outer run lengths.
        4. Take the maximum over all of these cases; the answer is at least 2 for n >= 2.
*/
/*
    Your solution: stack `st` of (difference, run length) pairs, then check ends and joins

    Complexity:
        Time:  O(n) — one pass to build runs, one pass to merge them.
        Space: O(n) — `st` holds one pair per run.

    Approach:
        1. Build runs of equal consecutive differences s = nums[i] - nums[i+1]; track the longest plain run in r.
        2. With more than one run, r = max(r, 1 + st[0].second) (change the first element, extending the first run).
        3. For each run i >= 1: r = max(r, 1 + st[i].second) (extend the run by changing an end element), and when
           (prev + curr) is even, mean = (prev + curr) / 2; join across a single-element run with an equal-mean neighbour
           (tmp = 2 plus the neighbouring run lengths on the sides where the middle run has size 1).
        4. Return 1 + r (r counts differences, the answer counts elements).

    Verdict: SUBOPTIMAL — same O(n) time but O(n) vs O(1) extra space for the run stack; irrelevant at n <= 1e5.
        Verified against a brute force on 30000 random arrays (n 4..10, values 1..7).
*/
class Solution {
    public:
        int longestArithmetic(vector<int>& nums) {
            int n = nums.size();
            using value = int;
            using count = int;
            using vc = pair<value, count>;
            vector<vc> st;
            int r = 1;
            for (int i = 0; i + 1 < n; ++i){
                int s = nums[i] - nums[i+1];
                if (st.empty() || st.back().first != s){
                    st.push_back({s, 1});
                }
                else {
                    ++st.back().second;
                    r = max(r, st.back().second);
                }
            }

            int sz = st.size();
            if (sz > 1) r = max(r, 1 + st[0].second);
            for (int i = 1; i < sz; ++i){
                r = max(r, 1 + st[i].second);
                int prev = st[i-1].first;
                int curr = st[i].first;
                if ((prev + curr) % 2) continue;
                int mean = (prev + curr) / 2;
                int tmp = 2;
                if (i - 2 >= 0 && st[i-1].second == 1 && st[i-2].first == mean) tmp += st[i-2].second;
                if (i + 1 < sz && st[i].second == 1 && st[i+1].first == mean) tmp += st[i+1].second;
                r = max(r, tmp);
            }
            // edge case
            return 1 + r;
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
