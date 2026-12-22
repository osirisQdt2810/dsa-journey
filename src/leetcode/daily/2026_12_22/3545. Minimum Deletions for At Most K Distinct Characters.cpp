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
    LC 3545 - Minimum Deletions for At Most K Distinct Characters
    https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/
    @status: self
    @time: 7
    @created: 2026-12-22 13:54

    You are given a string s consisting of lowercase English letters, and an integer k.

    Your task is to delete some (possibly none) of the characters in the string so that the number of distinct characters in the resulting string is at most k.

    Return the minimum number of deletions required to achieve this.

    Example 1:

    Input: s = "abc", k = 2
    Output: 1
    Explanation:
    - s has three distinct characters: 'a', 'b' and 'c', each with a frequency of 1.
    - Since we can have at most k = 2 distinct characters, remove all occurrences of any one character from the string.
    - For example, removing all occurrences of 'c' results in at most k distinct characters. Thus, the answer is 1.

    Example 2:

    Input: s = "aabb", k = 2
    Output: 0
    Explanation:
    - s has two distinct characters ('a' and 'b') with frequencies of 2 and 2, respectively.
    - Since we can have at most k = 2 distinct characters, no deletions are required. Thus, the answer is 0.

    Example 3:

    Input: s = "yyyzz", k = 1
    Output: 2
    Explanation:
    - s has two distinct characters ('y' and 'z') with frequencies of 3 and 2, respectively.
    - Since we can have at most k = 1 distinct character, remove all occurrences of any one character from the string.
    - Removing all 'z' results in at most k distinct characters. Thus, the answer is 2.

    Constraints:

    - 1 <= s.length <= 16
    - 1 <= k <= 16
    - s consists only of lowercase English letters.
*/
/*
    Best solution: delete the smallest letter frequencies until at most k distinct letters remain

    Complexity:
        Time:  O(n + 26 log 26) = O(n) — count the letters, sort 26 frequencies.
        Space: O(1) — 26 counters.

    Approach (detail):
        1. Count the frequency of each letter.
        2. To keep k distinct letters keep the k most frequent: deleting a whole letter costs its frequency,
           so the cheapest set to remove is the smallest frequencies.
        3. Let d = number of distinct letters; if d <= k the answer is 0, else add up the d - k smallest
           non-zero frequencies.
*/
/*
    Your solution: sort the 26 frequencies ascending and delete the non-zero ones in the first 26 - k slots

    Complexity:
        Time:  O(n) — counting; sorting 26 values is constant.
        Space: O(1).

    Approach:
        1. freq[26] counts the letters, sorted ascending (absent letters sort first as zeros).
        2. Slot c with 26 - c > k lies among the 26 - k smallest; its non-zero frequency is added to deletion.
        3. If d <= k all non-zero slots have c >= 26 - d >= 26 - k, so nothing is added (answer 0).

    Verdict: MATCHES BEST — same greedy, O(n). Checked by reading, not executed.
*/
class Solution {
    public:
        int minDeletion(string s, int k) {
            vector<int> freq(26);
            for (auto& c : s) freq[c-'a']++;
            sort(freq.begin(), freq.end());
            int deletion = 0;
            for (int c = 0; c < 26; ++c){
                if (freq[c] == 0) continue;
                if (26 - c > k) deletion += freq[c];
            }
            return deletion;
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
