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
    LC 2097 - Valid Arrangement of Pairs
    https://leetcode.com/problems/valid-arrangement-of-pairs/
    @status: self
    @created: 2026-12-08 16:19

    You are given a 0-indexed 2D integer array pairs where pairs[i] = [start_i, end_i]. An arrangement of pairs is valid if for every index i where 1 <= i < pairs.length, we have end_i-1 == start_i.

    Return any valid arrangement of pairs.

    Note: The inputs will be generated such that there exists a valid arrangement of pairs.

    Example 1:

    Input: pairs = [[5,1],[4,5],[11,9],[9,4]]
    Output: [[11,9],[9,4],[4,5],[5,1]]
    Explanation:
    This is a valid arrangement since end_i-1 always equals start_i.
    end_0 = 9 == 9 = start_1
    end_1 = 4 == 4 = start_2
    end_2 = 5 == 5 = start_3

    Example 2:

    Input: pairs = [[1,3],[3,2],[2,1]]
    Output: [[1,3],[3,2],[2,1]]
    Explanation:
    This is a valid arrangement since end_i-1 always equals start_i.
    end_0 = 3 == 3 = start_1
    end_1 = 2 == 2 = start_2
    The arrangements [[2,1],[1,3],[3,2]] and [[3,2],[2,1],[1,3]] are also valid.

    Example 3:

    Input: pairs = [[1,2],[1,3],[2,1]]
    Output: [[1,2],[2,1],[1,3]]
    Explanation:
    This is a valid arrangement since end_i-1 always equals start_i.
    end_0 = 2 == 2 = start_1
    end_1 = 1 == 1 = start_2

    Constraints:

    - 1 <= pairs.length <= 10^5
    - pairs[i].length == 2
    - 0 <= start_i, end_i <= 10^9
    - start_i != end_i
    - No two pairs are exactly the same.
    - There exists a valid arrangement of pairs.
*/
/*
    Best solution: Hierholzer's algorithm for an Eulerian path

    Complexity:
        Time:  O(V + E) — each edge is consumed once.
        Space: O(V + E) — adjacency, recursion / explicit stack, result.

    Approach (detail):
        1. Treat each pair [a, b] as a directed edge a -> b; a valid arrangement is an Eulerian path.
        2. Start at the vertex with out - in == 1; if none exists (all balanced) start anywhere with an out-edge.
        3. DFS: while the current vertex has an unused out-edge, remove it and recurse on its head;
           push the vertex after all its edges are used.
        4. Reverse the pushed order to get the vertex path; consecutive vertices form the pairs.
        5. The input guarantees a path exists, so no feasibility check is needed.
*/
/*
    Your solution: EulerianPathFinder (Hierholzer, recursive, unordered_set adjacency)

    Complexity:
        Time:  O(V + E) expected — edges are erased as they are used; hash operations are O(1) average.
        Space: O(V + E) — vertex map with in / out sets, recursion depth up to E.

    Approach:
        1. ConstructMapping fills outgoingEdges / ingoingEdges per vertex (pairs are distinct, so set size = degree).
        2. IsEulerianPath finds the vertex with out - in == 1 as m_startVertex and validates the degrees.
        3. FindEulerianPath falls back to any vertex with an out-edge, runs DFS, reverses the path,
           then checks that all edges were used.
        4. validArrangement turns each consecutive vertex pair of the path into [u, v].

    Verdict: MATCHES BEST — same algorithm; the recursion depth (up to 1e5) is the only risk on small
        stacks. Not re-run in this session.
*/
using TypeName = int;
class EulerianPathFinder
{
public:
    using EdgeVector = std::vector<std::vector<TypeName>>;

    struct Vertex
    {
        std::unordered_set<TypeName> outgoingEdges;
        std::unordered_set<TypeName> ingoingEdges;
    };

    explicit EulerianPathFinder(const EdgeVector& edges)
    {
        ConstructMapping(edges);
    }

    bool IsEulerianPath()
    {
        int startVertices = 0;
        int endVertices = 0;

        for (const auto& vertex : m_vertexMap)
        {
            int outDegree = vertex.second.outgoingEdges.size();
            int inDegree = vertex.second.ingoingEdges.size();

            if (outDegree - inDegree == 1)
            {
                startVertices++;
                m_startVertex = vertex.first;
            }
            else if (inDegree - outDegree == 1)
            {
                endVertices++;
            }
            else if (inDegree != outDegree)
            {
                return false;
            }
        }

        // For Eulerian Path, there should be at most one start and one end vertex
        return (startVertices <= 1 && endVertices <= 1);
    }

    bool FindEulerianPath(std::vector<TypeName>& eulerianPath)
    {
        if (!IsEulerianPath())
        {
            return false;
        }

        // If no specific starting vertex, pick any vertex with non-zero degree
        if (m_startVertex == -1)
        {
            for (const auto& vertex : m_vertexMap)
            {
                if (!vertex.second.outgoingEdges.empty())
                {
                    m_startVertex = vertex.first;
                    break;
                }
            }
        }

        DFS(m_startVertex, eulerianPath);
        std::reverse(eulerianPath.begin(), eulerianPath.end());

        // Check if all edges are used
        for (const auto& vertex : m_vertexMap)
        {
            if (!vertex.second.outgoingEdges.empty())
            {
                return false; // Not all edges are used
            }
        }

        return true;
    }

private:
    std::unordered_map<TypeName, Vertex> m_vertexMap;
    TypeName m_startVertex = -1;

    void ConstructMapping(const EdgeVector& edges)
    {
        for (const auto& edge : edges)
        {
            TypeName src{ edge.at(0) };
            TypeName dest{ edge.at(1) };

            m_vertexMap[src].outgoingEdges.insert(dest);
            m_vertexMap[dest].ingoingEdges.insert(src);
        }
    }

    void DFS(const TypeName& src, std::vector<TypeName>& path)
    {
        auto& edges = m_vertexMap[src].outgoingEdges;

        while (!edges.empty())
        {
            TypeName next = *edges.begin();
            edges.erase(edges.begin());

            DFS(next, path);
        }

        path.push_back(src);
    }
};

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        EulerianPathFinder finder(pairs);
        std::vector<TypeName> eulerianPath;
        finder.FindEulerianPath(eulerianPath);
        std::vector<vector<int>> res;
        for (int i = 0; i < eulerianPath.size() - 1; ++i){
            res.push_back({eulerianPath[i], eulerianPath[i+1]});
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
