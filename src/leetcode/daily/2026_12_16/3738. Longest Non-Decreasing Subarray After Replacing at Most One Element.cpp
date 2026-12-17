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
    LC 3738 - Longest Non-Decreasing Subarray After Replacing at Most One Element
    https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/
    @status: self
    @created: 2026-12-17 12:54

    You are given an integer array nums.

    You are allowed to replace at most one element in the array with any other integer value of your choice.

    Return the length of the longest non-decreasing subarray that can be obtained after performing at most one replacement.

    An array is said to be non-decreasing if each element is greater than or equal to its previous one (if it exists).

    Example 1:

    Input: nums = [1,2,3,1,2]
    Output: 4
    Explanation:
    Replacing nums[3] = 1 with 3 gives the array [1, 2, 3, 3, 2].
    The longest non-decreasing subarray is [1, 2, 3, 3], which has a length of 4.

    Example 2:

    Input: nums = [2,2,2,2,2]
    Output: 5
    Explanation:
    All elements in nums are equal, so it is already non-decreasing and the entire nums forms a subarray of length 5.

    Constraints:

    - 1 <= nums.length <= 10^5
    - -10^9 <= nums[i] <= 10^9​​​​​​​
*/
/*
    Best solution: DP over three running lengths (or prefix / suffix lengths), one pass

    Complexity:
        Time:  O(n) — one scan.
        Space: O(1) — a few running lengths (prefix / suffix arrays would be O(n)).

    Approach (detail):
        1. Let L[i] = length of the non-decreasing run ending at i, R[i] = the one starting at i.
        2. Replacing nums[i] with any integer can join the run ending at i-1 and the run starting at i+1
           iff nums[i-1] <= nums[i+1]; the length is then L[i-1] + 1 + R[i+1].
        3. Otherwise the best through i is max(L[i-1], R[i+1]) + 1 (replace i to extend one side).
        4. The answer is the maximum over all i (and over the plain runs); n <= 2 is always n.
        5. The same can be rolled into a single pass keeping "no replacement yet", "replacement used"
           and "current plain run" lengths.
*/
/*
    Your solution: rolling DP with x, y, z (no replacement used / replacement used / plain run)

    Complexity:
        Time:  O(n) — one loop.
        Space: O(1) — x, y, z, r.

    Approach:
        1. n <= 2 returns n; start with x = y = z = r = 1.
        2. z = plain non-decreasing run ending at i; x = 1 + old z (nums[i] replaced to fit, run ending at i);
           y = best run ending at i with the replacement already spent.
        3. y extends itself when nums[i] >= nums[i-1]; if nums[i] >= nums[i-2] (or i == 1) it may also
           come from x + 1 (replace nums[i-1]); otherwise at least 2.
        4. r keeps max(x, y) over the scan.

    Verdict: MATCHES BEST — O(n) time, O(1) space. Verified against a brute force on 30000 random arrays (n <= 9, values 0..5).
*/
class Solution {
    public:
        int longestSubarray(vector<int>& nums) {
            int n = nums.size();
            if (n <= 2) return n;

            int x = 1, y = 1, z = 1, r = 1;
            for (int i = 1; i < n; ++i){
                int nz = 1 + z * (nums[i] >= nums[i-1]);
                int nx = 1 + z;
                int ny = 1 + y * (nums[i] >= nums[i-1]);
                if (i == 1 || nums[i] >= nums[i-2]){
                    ny = max(ny, 1 + x);
                }
                else {
                    ny = max(ny, 2);
                }
                // int a = x, b = y, c = t;
                x = nx;
                y = ny;
                z = nz;
                r = max(r, max(x, y));
                // cout << "i=" << i << " x=" << x << " y=" << y << " ny1=" << ny1 << " ny2=" << ny2 << " t=" << t << " r=" << r << "\n";
            }
            return r;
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
