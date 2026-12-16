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
    LC 1992 - Find All Groups of Farmland
    https://leetcode.com/problems/find-all-groups-of-farmland/
    @status: self
    @created: 2026-12-15 11:46

    You are given a 0-indexed m x n binary matrix land where a 0 represents a hectare of forested land and a 1 represents a hectare of farmland.

    To keep the land organized, there are designated rectangular areas of hectares that consist entirely of farmland. These rectangular areas are called groups. No two groups are adjacent, meaning farmland in one group is not four-directionally adjacent to another farmland in a different group.

    land can be represented by a coordinate system where the top left corner of land is (0, 0) and the bottom right corner of land is (m-1, n-1). Find the coordinates of the top left and bottom right corner of each group of farmland. A group of farmland with a top left corner at (r_1, c_1) and a bottom right corner at (r_2, c_2) is represented by the 4-length array [r_1, c_1, r_2, c_2].

    Return a 2D array containing the 4-length arrays described above for each group of farmland in land. If there are no groups of farmland, return an empty array. You may return the answer in any order.

    Example 1:

    Input: land = [[1,0,0],[0,1,1],[0,1,1]]
    Output: [[0,0,0,0],[1,1,2,2]]
    Explanation:
    The first group has a top left corner at land[0][0] and a bottom right corner at land[0][0].
    The second group has a top left corner at land[1][1] and a bottom right corner at land[2][2].

    Example 2:

    Input: land = [[1,1],[1,1]]
    Output: [[0,0,1,1]]
    Explanation:
    The first group has a top left corner at land[0][0] and a bottom right corner at land[1][1].

    Example 3:

    Input: land = [[0]]
    Output: []
    Explanation:
    There are no groups of farmland.

    Constraints:

    - m == land.length
    - n == land[i].length
    - 1 <= m, n <= 300
    - land consists of only 0's and 1's.
    - Groups of farmland are rectangular in shape.
*/
/*
    Best solution: row-major scan, group corners by propagation (or top-left + extend)

    Complexity:
        Time:  O(m * n) — every cell is visited once.
        Space: O(1) beyond the output — the grid is reused as scratch.

    Approach (detail):
        1. Groups are axis-aligned rectangles that do not touch (not even 4-adjacent).
        2. In row-major order the first cell of a group is its top-left corner and the last one its bottom-right.
        3. So: a '1' with no '1' above or to the left starts a new group; any other '1' belongs to the group
           of the neighbour and updates that group's bottom-right.
        4. (Equivalent: on a top-left corner, extend right and down to find the bottom-right, then zero the rectangle.)
*/
/*
    Your solution: label cells with the group index while scanning

    Complexity:
        Time:  O(m * n).
        Space: O(1) extra besides `res` — land[i][j] is overwritten with the group id + 1.

    Approach:
        1. For each 1-cell, if the left neighbour is farmland copy its id and set that group's bottom-right to (i, j).
        2. Else if the upper neighbour is farmland do the same.
        3. Otherwise push {i, j, i, j} as a new group and store res.size() as its id.

    Verdict: MATCHES BEST — same complexity as the documented optimum. Checked on a 3x3 sample; mutates the input.
*/
class Solution {
    public:
        vector<vector<int>> findFarmland(vector<vector<int>>& land) {
            vector<vector<int>> res;

            int m = land.size(), n = land[0].size();
            for (int i = 0; i < m; ++i){
                for (int j = 0; j < n; ++j){
                    if (land[i][j] == 0) continue;
                    if (j > 0 && land[i][j-1]){
                        int idx = (land[i][j] = land[i][j-1]) - 1;
                        res[idx][2] = i;
                        res[idx][3] = j;
                        continue;
                    }

                    if (i > 0 && land[i-1][j]){
                        int idx = (land[i][j] = land[i-1][j]) - 1;
                        res[idx][2] = i;
                        res[idx][3] = j;
                        continue;
                    }

                    res.push_back({i, j, i, j});
                    land[i][j] = res.size();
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
    return 0;
}
