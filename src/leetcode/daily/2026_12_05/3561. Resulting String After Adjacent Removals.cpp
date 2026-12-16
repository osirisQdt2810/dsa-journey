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
    LC 3561 - Resulting String After Adjacent Removals
    https://leetcode.com/problems/resulting-string-after-adjacent-removals/
    @status: self
    @created: 2026-12-08 16:19

    You are given a string s consisting of lowercase English letters.

    You must repeatedly perform the following operation while the string s has at least two consecutive characters:

    - Remove the leftmost pair of adjacent characters in the string that are consecutive in the alphabet, in either order (e.g., 'a' and 'b', or 'b' and 'a').
    - Shift the remaining characters to the left to fill the gap.

    Return the resulting string after no more operations can be performed.

    Note: Consider the alphabet as circular, thus 'a' and 'z' are consecutive.

    Example 1:

    Input: s = "abc"
    Output: "c"
    Explanation:
    - Remove "ab" from the string, leaving "c" as the remaining string.
    - No further operations are possible. Thus, the resulting string after all possible removals is "c".

    Example 2:

    Input: s = "adcb"
    Output: ""
    Explanation:
    - Remove "dc" from the string, leaving "ab" as the remaining string.
    - Remove "ab" from the string, leaving "" as the remaining string.
    - No further operations are possible. Thus, the resulting string after all possible removals is "".

    Example 3:

    Input: s = "zadb"
    Output: "db"
    Explanation:
    - Remove "za" from the string, leaving "db" as the remaining string.
    - No further operations are possible. Thus, the resulting string after all possible removals is "db".

    Constraints:

    - 1 <= s.length <= 10^5
    - s consists only of lowercase English letters.
*/
/*
    Best solution: stack (the result string itself)

    Complexity:
        Time:  O(n) — each character is pushed or popped once.
        Space: O(n) — the stack is the output.

    Approach (detail):
        1. Removing a pair of consecutive letters can only expose a new adjacent pair at the cut point,
           so a stack handles all cascades in a single left-to-right pass.
        2. For each character, compare it with the stack top; adjacent in the alphabet (circular,
           'a' and 'z' included) means |diff| == 1 or 25 -> pop.
        3. Otherwise push. The stack content is the answer.
*/
/*
    Your solution: result string used as a stack

    Complexity:
        Time:  O(n) — one pass, amortised O(1) push / pop.
        Space: O(n) — `res`.

    Approach:
        1. res starts empty; for each c, if res is empty push c.
        2. diff = abs(c - res.back()); diff == 1 or 25 -> pop_back(), else push_back(c).
        3. Return res.

    Verdict: MATCHES BEST — the documented optimum.
*/
class Solution {
    public:
        string resultingString(string s) {
            string res = "";
            for (auto& c : s){
                if (res.empty()){
                    res.push_back(c);
                    continue;
                }
                int diff = abs(c - res.back());
                if (diff == 1 || diff == 25){
                    res.pop_back();
                }
                else {
                    res.push_back(c);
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
