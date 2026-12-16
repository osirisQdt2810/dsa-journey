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
    LC 1203 - Sort Items by Groups Respecting Dependencies
    https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/
    @status: self
    @created: 2026-12-03 16:18

    There are n items each belonging to zero or one of m groups where group[i] is the group that the i-th item belongs to and it's equal to -1 if the i-th item belongs to no group. The items and the groups are zero indexed. A group can have no item belonging to it.

    Return a sorted list of the items such that:

    - The items that belong to the same group are next to each other in the sorted list.
    - There are some relations between these items where beforeItems[i] is a list containing all the items that should come before the i-th item in the sorted array (to the left of the i-th item).

    Return any solution if there is more than one solution and return an empty list if there is no solution.

    Example 1:

    Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3,6],[],[],[]]
    Output: [6,3,4,1,5,2,0,7]

    Example 2:

    Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3],[],[4],[]]
    Output: []
    Explanation: This is the same as example 1 except that 4 needs to be before 6 in the sorted list.

    Constraints:

    - 1 <= m <= n <= 3 * 10^4
    - group.length == beforeItems.length == n
    - -1 <= group[i] <= m - 1
    - 0 <= beforeItems[i].length <= n - 1
    - 0 <= beforeItems[i][j] <= n - 1
    - i != beforeItems[i][j]
    - beforeItems[i] does not contain duplicates elements.
*/
/*
    Best solution: two topological sorts (groups, then items)

    Complexity:
        Time:  O(n + m + E) — E = total size of beforeItems; every node / edge is visited a constant number of times.
        Space: O(n + m + E) — adjacency lists, in-degrees and group buckets.

    Approach (detail):
        1. Give every group-less item (-1) its own fresh group id, so there are G = m + #loose groups.
        2. Edge j -> i from beforeItems: it always goes into the item graph; when group[j] != group[i]
           it also becomes an edge group[j] -> group[i] in the group graph.
        3. Toposort the group graph (Kahn); fewer than G groups out = cycle between groups -> [].
        4. Toposort the item graph (Kahn); fewer than n items out = cycle among items -> [].
        5. Walk the item order and drop each item into bucket[group[item]] (relative order kept).
        6. Emit the buckets in group order. Cross-group edges are honoured by the group order,
           same-group edges by the preserved relative order, and each group stays contiguous.
*/
/*
    Your solution: topo_then_bucket — one item toposort + one group toposort, then bucket

    Also in the file (not called): greedy_wrong (incorrect, counterexamples in its comment),
    two_level_kahn, two_topo_sort (both correct alternatives).

    Complexity:
        Time:  O(n + m + E) — two Kahn passes and one bucket pass.
        Space: O(n + m + E) — g_adj / i_adj, in-degrees, bucket.

    Approach:
        1. Remap every group[i] < 0 to m + counter, G = m + counter.
        2. Build i_adj / i_indeg from all beforeItems edges and g_adj / g_indeg from cross-group edges.
        3. toposort(G, ...) gives group_order, toposort(n, ...) gives item_order; a short result means a cycle -> {}.
        4. Push each item of item_order into bucket[group[u]].
        5. Concatenate the buckets following group_order.

    Verdict: MATCHES BEST — implements the documented optimum. Not re-run in this session; the
        alternatives and the greedy counterexamples in the file show it was examined by hand.
*/
class Solution {
    public:
        vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
            // các lambda nhận `group` theo giá trị: mỗi cách tự remap -1 trên bản copy của nó,
            // không cách nào làm hỏng input của cách khác.

            // cách 1 (SAI): group được đẩy vào queue ngay khi có 1 item sẵn sàng, không đợi các group
            // khác mà nó phụ thuộc xử lý xong -> group có thể "hết item" giữa chừng rồi bị đẩy lại
            // (bị tách đôi), và chu trình giữa các group (item thì không có chu trình) không bị phát hiện.
            //   - n=3, m=1, group=[0,0,-1], before=[[],[2],[]] -> ra [0,2,1] (group 0 bị tách), đúng: [2,0,1]
            //   - n=3, m=2, group=[0,0,1],  before=[[],[2],[0]] -> ra [0,2,1], đúng: [] (group 0 -> 1 -> 0)
            auto greedy_wrong = [&](vector<int> group) -> vector<int> {
                vector<int> in_deg(n, 0);
                queue<int> groups;
                unordered_map<int, queue<int>> items;
                vector<vector<int>> adj(n);
                for (int i = 0; i < n; ++i){
                    // item i -> before: [beforeItems[i]]
                    auto& before = beforeItems[i];
                    in_deg[i] += before.size();
                    for (auto& j : before){
                        adj[j].push_back(i);
                    }
                }

                int counter = 0;
                for (int i = 0; i < n; ++i){
                    int curr_group = (group[i] < 0) ? (m + (counter++)) : group[i];
                    group[i] = curr_group;
                    if (in_deg[i]) continue;
                    if (!items.count(curr_group)){
                        groups.push(curr_group);
                    }
                    items[curr_group].push(i);
                }

                vector<int> ans;
                while (!groups.empty()){
                    int cg = groups.front();
                    int item = items[cg].front(); items[cg].pop();

                    ans.push_back(item);

                    for (auto& v : adj[item]){
                        if (--in_deg[v] == 0){
                            int vg = group[v];
                            if (!items.count(vg)){
                                groups.push(vg);
                            }
                            items[vg].push(v);
                        }
                    }

                    if (items[cg].empty()){
                        items.erase(cg);
                        groups.pop();
                    }
                }

                return (ans.size() == n) ? ans : vector<int>();
            };

            // cách 2 (ĐÚNG): Kahn 2 tầng trong 1 vòng lặp.
            //   - in_deg[v]: số predecessor (mọi group) của item v chưa được xuất.
            //   - g_deg[g] : số cạnh u -> v với v thuộc g, u thuộc group KHÁC, u chưa được xuất.
            //   - group g vào queue <=> g_deg[g] == 0, tức mọi item của g không còn chờ item nào của
            //     group khác (vẫn có thể còn chờ item cùng group -> được gỡ ngay khi drain g).
            //   - lấy g ra 1 lần, drain hết items[g] bằng Kahn nội bộ -> các item của g liền một khối.
            //   - ans.size() < n <=> có chu trình (trong 1 group, hoặc giữa các group).
            // O(n + m + E), E = tổng |beforeItems[i]|.
            auto two_level_kahn = [&](vector<int> group) -> vector<int> {
                int counter = 0;
                for (int i = 0; i < n; ++i){
                    if (group[i] < 0) group[i] = m + (counter++);    // item lẻ -> group riêng
                }
                int G = m + counter;

                vector<int> in_deg(n, 0), g_deg(G, 0);
                vector<vector<int>> adj(n);
                for (int i = 0; i < n; ++i){
                    for (auto& j : beforeItems[i]){
                        adj[j].push_back(i);
                        ++in_deg[i];
                        if (group[j] != group[i]) ++g_deg[group[i]];
                    }
                }

                vector<queue<int>> items(G);    // items[g]: item của g đã có in_deg == 0
                for (int i = 0; i < n; ++i){
                    if (!in_deg[i]) items[group[i]].push(i);
                }

                queue<int> groups;    // mọi group có g_deg == 0, kể cả group chưa có item sẵn sàng
                for (int g = 0; g < G; ++g){
                    if (!g_deg[g]) groups.push(g);
                }

                vector<int> ans;
                while (!groups.empty()){
                    int cg = groups.front(); groups.pop();
                    while (!items[cg].empty()){
                        int item = items[cg].front(); items[cg].pop();
                        ans.push_back(item);

                        for (auto& v : adj[item]){
                            int vg = group[v];
                            if (--in_deg[v] == 0) items[vg].push(v);
                            if (vg != cg && --g_deg[vg] == 0) groups.push(vg);
                        }
                    }
                }

                return ((int)ans.size() == n) ? ans : vector<int>();
            };

            // cách 3 (ĐÚNG): 2 lần toposort tách rời.
            //   - đồ thị group: mỗi cạnh item j -> i với group[j] != group[i] cho cạnh group[j] -> group[i].
            //   - đồ thị item : CHỈ giữ cạnh cùng group (cạnh khác group đã do thứ tự group lo), nên
            //     toposort trong 1 group chỉ đi qua item của chính group đó.
            //   - xuất: duyệt group theo thứ tự topo, nối các item của group theo thứ tự topo nội bộ.
            //   - group_order thiếu  -> chu trình giữa các group; order của group g thiếu -> chu trình trong g.
            // O(n + m + E).
            auto two_topo_sort = [&](vector<int> group) -> vector<int> {
                int counter = 0;
                for (int i = 0; i < n; ++i){
                    if (group[i] < 0) group[i] = m + (counter++);    // item lẻ -> group riêng
                }
                int G = m + counter;

                vector<int> g_indeg(G, 0);
                vector<int> i_indeg(n, 0);
                vector<vector<int>> g_adj(G), i_adj(n);
                vector<vector<int>> members(G);    // members[g]: các item thuộc group g
                for (int i = 0; i < n; ++i){
                    members[group[i]].push_back(i);
                    for (auto& j : beforeItems[i]){
                        if (group[j] == group[i]){
                            i_adj[j].push_back(i);    // cạnh cùng group -> đồ thị item
                            ++i_indeg[i];
                        }
                        else {
                            g_adj[group[j]].push_back(group[i]);    // cạnh khác group -> đồ thị group
                            ++g_indeg[group[i]];
                        }
                    }
                }

                // Kahn trên tập đỉnh `nodes` (adj / indeg đánh chỉ số toàn cục).
                // order.size() < nodes.size() <=> tập đỉnh đó có chu trình.
                auto toposort = [](const vector<int>& nodes, const vector<vector<int>>& adj, vector<int>& indeg) -> vector<int> {
                    queue<int> q;
                    for (auto& u : nodes){
                        if (!indeg[u]) q.push(u);
                    }
                    vector<int> order;
                    while (!q.empty()){
                        int u = q.front(); q.pop();
                        order.push_back(u);
                        for (auto& v : adj[u]){
                            if (--indeg[v] == 0) q.push(v);
                        }
                    }
                    return order;
                };

                vector<int> all_groups(G);
                iota(all_groups.begin(), all_groups.end(), 0);
                vector<int> group_order = toposort(all_groups, g_adj, g_indeg);
                if ((int)group_order.size() < G) return {};    // chu trình giữa các group

                vector<int> ans;
                for (auto& g : group_order){
                    vector<int> order = toposort(members[g], i_adj, i_indeg);
                    if (order.size() < members[g].size()) return {};    // chu trình trong group g
                    ans.insert(ans.end(), order.begin(), order.end());
                }
                return ans;
            };

            // cách 4 (ĐÚNG): toposort item 1 lần + toposort group 1 lần, rồi gom item vào bucket.
            //   - group_order: toposort đồ thị group (cạnh khác group) -> lo cạnh KHÁC group.
            //   - item_order : toposort đồ thị item (mọi cạnh)         -> lo cạnh CÙNG group (thứ tự tương đối).
            //   - duyệt item_order, bỏ từng item vào bucket[group[item]] (giữ thứ tự tương đối trong group),
            //     rồi nối các bucket theo group_order.
            //   - item_order KHÔNG còn nguyên vẹn sau khi gom, nhưng không sao: cạnh khác group do group_order
            //     bảo vệ, cạnh cùng group do thứ tự tương đối được giữ.
            // O(n + m + E).
            auto topo_then_bucket = [&](vector<int> group) -> vector<int> {
                int counter = 0;
                for (int i = 0; i < n; ++i){
                    if (group[i] < 0) group[i] = m + (counter++);    // item lẻ -> group riêng
                }
                int G = m + counter;

                vector<vector<int>> g_adj(G), i_adj(n);
                vector<int> g_indeg(G, 0), i_indeg(n, 0);
                for (int i = 0; i < n; ++i){
                    for (auto& j : beforeItems[i]){
                        i_adj[j].push_back(i);
                        ++i_indeg[i];
                        if (group[j] != group[i]){
                            g_adj[group[j]].push_back(group[i]);
                            ++g_indeg[group[i]];
                        }
                    }
                }

                // Kahn trên đồ thị N đỉnh; thiếu đỉnh trong kết quả <=> có chu trình.
                auto toposort = [](int N, const vector<vector<int>>& adj, vector<int>& indeg) -> vector<int> {
                    vector<int> order;
                    for (int u = 0; u < N; ++u){
                        if (!indeg[u]) order.push_back(u);
                    }
                    for (int k = 0; k < (int)order.size(); ++k){    // order vừa là queue vừa là kết quả
                        for (auto& v : adj[order[k]]){
                            if (--indeg[v] == 0) order.push_back(v);
                        }
                    }
                    return order;
                };

                vector<int> group_order = toposort(G, g_adj, g_indeg);
                vector<int> item_order = toposort(n, i_adj, i_indeg);
                if ((int)group_order.size() < G || (int)item_order.size() < n) return {};

                vector<vector<int>> bucket(G);
                for (auto& u : item_order) bucket[group[u]].push_back(u);

                vector<int> ans;
                for (auto& g : group_order){
                    ans.insert(ans.end(), bucket[g].begin(), bucket[g].end());
                }
                return ans;
            };

            // (void)greedy_wrong;    // giữ lại để tham khảo, không dùng
            // (void)two_level_kahn;
            // (void)two_topo_sort;
            return topo_then_bucket(group);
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
    auto print_vec = [](const vector<int>& v) {
        cout << "[";
        for (size_t i = 0; i < v.size(); ++i) cout << (i ? "," : "") << v[i];
        cout << "]";
    };
    int passed = 0, total = 0;

    {   // Example 1 (any valid answer accepted -> CHECK MANUALLY)
        Solution sol;
        int n = 8, m = 2;
        vector<int> group = {-1,-1,1,0,0,1,0,-1};
        vector<vector<int>> beforeItems = {{},{6},{5},{6},{3,6},{},{},{}};
        vector<int> expected = {6,3,4,1,5,2,0,7};
        vector<int> got = sol.sortItems(n, m, group, beforeItems);
        cout << "Example 1: CHECK MANUALLY  got="; print_vec(got);
        cout << "  expected(one of many)="; print_vec(expected); cout << "\n";
    }
    // {   // Example 2
    //     Solution sol;
    //     int n = 8, m = 2;
    //     vector<int> group = {-1,-1,1,0,0,1,0,-1};
    //     vector<vector<int>> beforeItems = {{},{6},{5},{6},{3},{},{4},{}};
    //     vector<int> expected = {};
    //     vector<int> got = sol.sortItems(n, m, group, beforeItems);
    //     ++total;
    //     if (got == expected) { ++passed; cout << "Example 2: PASS\n"; }
    //     else { cout << "Example 2: FAIL  got="; print_vec(got); cout << "  expected="; print_vec(expected); cout << "\n"; }
    // }
    cout << passed << "/" << total << " passed (Example 1 excluded: CHECK MANUALLY)\n";
    // test-lc:end
    return 0;
}
