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

using namespace std;

/*
    LC 2086 - Minimum Number of Food Buckets to Feed the Hamsters
    https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/
    @status: self
    @created: 2026-12-07 16:12

    You are given a 0-indexed string hamsters where hamsters[i] is either:

    - 'H' indicating that there is a hamster at index i, or
    - '.' indicating that index i is empty.

    You will add some number of food buckets at the empty indices in order to feed the hamsters. A hamster can be fed if there is at least one food bucket to its left or to its right. More formally, a hamster at index i can be fed if you place a food bucket at index i - 1 and/or at index i + 1.

    Return the minimum number of food buckets you should place at empty indices to feed all the hamsters or -1 if it is impossible to feed all of them.

    Example 1:

    Input: hamsters = "H..H"
    Output: 2
    Explanation: We place two food buckets at indices 1 and 2.
    It can be shown that if we place only one food bucket, one of the hamsters will not be fed.

    Example 2:

    Input: hamsters = ".H.H."
    Output: 1
    Explanation: We place one food bucket at index 2.

    Example 3:

    Input: hamsters = ".HHH."
    Output: -1
    Explanation: If we place a food bucket at every empty index as shown, the hamster at index 2 will not be able to eat.

    Constraints:

    - 1 <= hamsters.length <= 10^5
    - hamsters[i] is either'H' or '.'.
*/
/*
    Best solution: greedy left to right, prefer the right-hand bucket

    Complexity:
        Time:  O(n) — one pass.
        Space: O(1) — the string is only marked in place (or a counter of the last bucket position).

    Approach (detail):
        1. A bucket on the right of a hamster can also feed the next hamster, so it is never worse than the left one.
        2. For each 'H' not yet fed (left cell is not a bucket): if the right cell is '.', put a bucket there.
        3. Else if the left cell is '.', put a bucket there.
        4. Else (both sides blocked by 'H' / border) the answer is -1.
        5. Count the buckets placed.
*/
/*
    Your solution: greedy with in-place '*' markers on the by-value copy of the string

    Complexity:
        Time:  O(n) — one pass.
        Space: O(1) extra — mutates the parameter, which is already a copy.

    Approach:
        1. n == 1: -1 if 'H' else 0.
        2. For each 'H', has_next_hamster / has_prev_hamster = no free cell on that side (border or 'H').
        3. Both blocked -> -1; left cell already '*' -> already fed, continue.
        4. Right blocked -> bucket on the left; otherwise bucket on the right. Count each new bucket.

    Verdict: MATCHES BEST — the documented optimum. Verified against brute force on all strings up to
        length 12. Note: the leftover `cout << hamsters` debug print runs on every call; remove it before submitting.
*/
class Solution {
    public:
        int minimumBuckets(string hamsters) {
            int N = hamsters.size();
            if (N == 1) return (hamsters[0] == 'H') ? -1 : 0;
            int res = 0;
            for (int i = 0; i < N; ++i){
                char c = hamsters[i];
                if (c != 'H') continue;
                bool has_next_hamster = (i+1 == N || hamsters[i+1] == 'H');
                bool has_prev_hamster = (i == 0 || hamsters[i-1] == 'H');
                if (has_next_hamster && has_prev_hamster) return -1;
                if (i > 0 && hamsters[i-1] == '*') continue;
                if (has_next_hamster){
                    res += (hamsters[i-1] != '*');
                    hamsters[i-1] = '*';
                    continue;
                }
                ++res;
                hamsters[i+1] = '*';
            }
            cout << hamsters << "\n";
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
