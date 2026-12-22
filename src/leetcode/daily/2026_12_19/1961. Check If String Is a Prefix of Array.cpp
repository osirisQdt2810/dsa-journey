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
    LC 1961 - Check If String Is a Prefix of Array
    https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/
    @status: self
    @time: 89
    @created: 2026-12-22 13:54

    Given a string s and an array of strings words, determine whether s is a prefix string of words.

    A string s is a prefix string of words if s can be made by concatenating the first k strings in words for some positive k no larger than words.length.

    Return true if s is a prefix string of words, or false otherwise.

    Example 1:

    Input: s = "iloveleetcode", words = ["i","love","leetcode","apples"]
    Output: true
    Explanation:
    s can be made by concatenating "i", "love", and "leetcode" together.

    Example 2:

    Input: s = "iloveleetcode", words = ["apples","i","love","leetcode"]
    Output: false
    Explanation:
    It is impossible to make s using a prefix of arr.

    Constraints:

    - 1 <= words.length <= 100
    - 1 <= words[i].length <= 20
    - 1 <= s.length <= 1000
    - words[i] and s consist of only lowercase English letters.
*/
/*
    Best solution: walk the concatenation of words against s

    Complexity:
        Time:  O(|s|) — at most |s| + 1 characters are compared before returning.
        Space: O(1) — one index.

    Approach (detail):
        1. s is a prefix string iff s equals words[0] + ... + words[k-1] exactly for some k >= 1.
        2. Compare s and the concatenation character by character without building it.
        3. A mismatch, or the words running out of characters before s ends, means false.
        4. The moment the compared length equals |s| at a word boundary, return true; ending mid-word is false.
*/
/*
    Your solution: index l over s while scanning every character of every word

    Complexity:
        Time:  O(|s|) — returns on the first mismatch; s[|s|] is '\0' so overrunning s mismatches immediately.
        Space: O(1).

    Approach:
        1. l = number of matched characters.
        2. For each word, compare each char with s[l], mismatch -> false, else ++l.
        3. After a word: l == |s| -> true (exact boundary); the l > |s| check is unreachable.
        4. Words exhausted without reaching |s| -> false.

    Verdict: MATCHES BEST — optimal O(|s|) walk. Checked by reading, not executed.
*/
class Solution {
    public:
        bool isPrefixString(string s, vector<string>& words) {
            int l = 0, sz = s.size();

            for (auto& word : words){
                for (auto& c : word){
                    if (c != s[l]) return false;
                    ++l;
                }
                if (l == sz) return true;
                if (l > sz) return false;
            }
            return false;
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
