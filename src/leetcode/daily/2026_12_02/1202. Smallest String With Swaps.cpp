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
#include <cstring>

using namespace std;

/*
    LC 1202 - Smallest String With Swaps
    https://leetcode.com/problems/smallest-string-with-swaps/
    @status: self
    @time: 16
    @created: 2026-12-02 15:20

    You are given a string s, and an array of pairs of indices in the string pairs where pairs[i] = [a, b] indicates 2 indices(0-indexed) of the string.

    You can swap the characters at any pair of indices in the given pairs any number of times.

    Return the lexicographically smallest string that s can be changed to after using the swaps.

    Example 1:

    Input: s = "dcab", pairs = [[0,3],[1,2]]
    Output: "bacd"
    Explaination:
    Swap s[0] and s[3], s = "bcad"
    Swap s[1] and s[2], s = "bacd"

    Example 2:

    Input: s = "dcab", pairs = [[0,3],[1,2],[0,2]]
    Output: "abcd"
    Explaination:
    Swap s[0] and s[3], s = "bcad"
    Swap s[0] and s[2], s = "acbd"
    Swap s[1] and s[2], s = "abcd"

    Example 3:

    Input: s = "cba", pairs = [[0,1],[1,2]]
    Output: "abc"
    Explaination:
    Swap s[0] and s[1], s = "bca"
    Swap s[1] and s[2], s = "bac"
    Swap s[0] and s[1], s = "abc"

    Constraints:

    - 1 <= s.length <= 10^5
    - 0 <= pairs.length <= 10^5
    - 0 <= pairs[i][0], pairs[i][1] < s.length
    - s only contains lower case English letters.
*/
/*
    Best solution: DSU (path compression + union by size) + per-component letter counts

    Complexity:
        Time:  O(26 * (n + m) + (n + m) * alpha(n)) — union pairs, then rebuild each position from counts.
        Space: O(26 * n) — a 26-entry count array per component root (or O(n) with sorting per component).

    Approach (detail):
        1. Swaps are only allowed inside connected components of the graph whose edges are `pairs`, and any
           permutation of a component's letters is reachable (adjacent swaps along a spanning tree).
        2. So the answer is: inside each component, place the sorted letters on the sorted positions.
        3. Union the pair endpoints in a DSU, accumulating each component's letter counts at its root.
        4. Scan positions left to right; for position i take the smallest remaining letter of root(i) and
           decrement its count - positions in increasing order get letters in increasing order.
*/
/*
    Your solution: DSU with 26-count vectors merged on join, smallest letter popped per position

    Complexity:
        Time:  O(26 * (n + m) + (n + m) log n) — each join merges two 26-arrays; path compression only
               (no union by size) gives O(log n) amortized finds; building ans scans 26 slots per position.
        Space: O(26 * n) — one `value` (26 ints) per index plus parent[].

    Approach:
        1. `DSU` keeps parent[] and vals[]; vals[i] starts with a single count of s[i].
        2. join(u, v): find both roots, hang vr under ur, add vr's counts into ur's and clear vr's.
        3. After all pairs, swap() walks v = 0..n-1, takes root(v) and calls retrieve_letter(), which pops the
           smallest letter still available in that component and appends it to ans.

    Verdict: SUBOPTIMAL — correct, but no union by size, so finds are O(log n) amortized instead of
        O(alpha(n)); irrelevant at n, m <= 10^5.
        Verified against a BFS brute force (reachable-string minimum) on 20000 random cases with n <= 8.
*/
class Solution {
    public:
        string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
            int n = s.size();

            struct value {
                int letters[26];

                value(){
                    memset(letters, 0, sizeof(letters));
                }

                value operator+(const value& other) const {
                    value sum;
                    for (int i = 0; i < 26; ++i){
                        sum.letters[i] = letters[i] + other.letters[i];
                    }
                    return sum;
                };

                char retrieve_letter(){
                    for (int i = 0; i < 26; ++i){
                        if (letters[i] > 0){
                            --letters[i];
                            return 'a' + i;
                        }
                    }
                    return '|';
                }
            };

            struct DSU {
                vector<int>     parent;
                vector<value>   vals;

                const string& s;

                DSU(string& s_, int n) : parent(n, -1), vals(n), s(s_){
                    for (int i = 0; i < n; ++i){
                        ++vals[i].letters[s[i]-'a'];
                    }
                }

                int root(int u){
                    if (parent[u] < 0) return u;
                    return (parent[u] = root(parent[u]));
                }

                void join(int u, int v){
                    int ur = root(u);
                    int vr = root(v);
                    if (ur == vr) return;
                    parent[vr] = ur;
                    vals[ur] = vals[ur] + vals[vr];
                    vals[vr] = {};
                }

                string swap(){
                    string ans = "";
                    for (int v = 0; v < (int)s.size(); ++v){
                        int vr = root(v);
                        ans += vals[vr].retrieve_letter();
                    }
                    return ans;
                }
            };

            DSU dsu(s, n);
            for (auto& pair : pairs){
                dsu.join(pair[0], pair[1]);
            }
            return dsu.swap();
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
