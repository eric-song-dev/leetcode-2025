/*
Shortest Hops Around a Failure Radius
hard
Google
Machine Learning Engineer
Quick Overview
A graph coding question about servers that pass messages over unit-length links: return the shortest hop distance from a start server to every reachable healthy server when some servers have failed and each failure also disables every server within a given radius. It tests shortest paths in unweighted graphs, blocked nodes and edge cases such as a failed start.

Servers in a network pass messages to each other over undirected links, and every link counts as one hop. Some servers have failed, and a failure also takes down every server within a given number of hops of the failed server. Given a start server, return the shortest hop distance from it to every healthy server that a message can reach.

Simpler versions of this question are special cases of it: with an empty failed list nothing is disabled, with radius = 0 only the failed servers themselves are, and the distance to a particular server, or whether it can be reached at all, is read off the returned list.

Implement distances_after_failures(n, edges, start, failed, radius).

Rules
The servers are labelled 0 to n - 1. Each [u, v] in edges is an undirected link of length 1 between servers u and v.
start and the entries of failed may be n or larger; such an id names a server that does not exist. A failed server that does not exist disables nothing.
A server is disabled when its shortest distance in the full original graph to at least one existing failed server is at most radius. That distance counts every link, including links that pass through other failed or disabled servers. A failed server is at distance 0 from itself, so it is always disabled.
Disabled servers do not spread the failure further: the radius is measured from the failed servers only, never from the servers they take down.
If start does not exist or is disabled, return an empty list. A failed or disabled start reaches nothing, not even itself.
Otherwise a message leaves start and travels along links, passing through and arriving at servers that are not disabled only. For every such server it can reach, including start itself at distance 0, report the smallest number of links on such a path.
Return a list of [server, distance] pairs, one per reachable server that is not disabled, sorted by server in ascending order. Disabled and unreachable servers do not appear.
Every input value and every returned distance (at most n - 1) fits in a 32-bit signed integer; no value exceeds 2^31 - 1.

Examples
Both examples use the same network:

n = 9
edges = [[1, 3], [3, 4], [4, 8], [1, 2], [2, 6], [6, 7], [7, 8], [0, 5]]

1 --- 3 --- 4 --- 8
|                 |
2 --- 6 --- 7 ----+

0 --- 5
Example 1

Input:  n = 9, edges = (above), start = 1, failed = [4], radius = 0
Output: [[1, 0], [2, 1], [3, 1], [6, 2], [7, 3], [8, 4]]
Only server 4 is disabled. Server 3 is still reachable, but nothing lies beyond it, and a message to 8 must now take 1 -> 2 -> 6 -> 7 -> 8, four links. Servers 0 and 5 are in a separate component, so they are unreachable and do not appear.

Example 2

Input:  n = 9, edges = (above), start = 1, failed = [6, 12], radius = 1
Output: [[1, 0], [3, 1], [4, 2], [8, 3]]
Server 12 does not exist and disables nothing. Server 6 and its neighbours 2 and 7 are within one link of the failure, so all three are disabled. From 1 the message reaches 3, 4 and 8 along the top row; the only other link out of 8 leads to the disabled server 7.

Constraints
1 <= n <= 10^5
0 <= len(edges) <= 2 * 10^5; for every edge 0 <= u, v <= n - 1 and u != v, and no link is listed twice.
0 <= start <= 2 * 10^5
0 <= len(failed) <= 10^5; the entries of failed are distinct integers in [0, 2 * 10^5].
0 <= radius <= 10^5
The graph need not be connected.
Examples
Example 1
Input
(9, [[1, 3], [3, 4], [4, 8], [1, 2], [2, 6], [6, 7], [7, 8], [0, 5]], 1, [], 0)
Output
[[1, 0], [2, 1], [3, 1], [4, 2], [6, 2], [7, 3], [8, 3]]
Notes
Source Example 1: no failures; 8 is three links away via 3 and 4; servers 0 and 5 sit in another component and are omitted; output is sorted by server id, not discovery order.
Example 2
Input
(9, [[1, 3], [3, 4], [4, 8], [1, 2], [2, 6], [6, 7], [7, 8], [0, 5]], 1, [4], 0)
Output
[[1, 0], [2, 1], [3, 1], [6, 2], [7, 3], [8, 4]]
Notes
Source Example 2: radius 0 disables only server 4, so 8 needs the longer way round the cycle, four links.
Constraints
1 <= n <= 10^5
0 <= len(edges) <= 2 * 10^5; for every edge 0 <= u, v <= n - 1 and u != v, and no link is listed twice.
0 <= start <= 2 * 10^5
0 <= len(failed) <= 10^5; the entries of failed are distinct integers in [0, 2 * 10^5].
0 <= radius <= 10^5
The graph need not be connected.
*/

#include <vector>
#include <queue>
class Solution {
public:
    std::vector<std::vector<int>> distances_after_failures(int n, const std::vector<std::vector<int>>& edges, int start, const std::vector<int>& failed, int radius) {
        // edge case
        if (n <= 0 || start < 0 || start >= n || radius < 0) {
            return {};
        }

        // build an undirected adjacency list
        std::vector<std::vector<int>> graph(n);
        for (const auto& edge : edges) {
            graph[edge[0]].push_back(edge[1]);
            graph[edge[1]].push_back(edge[0]);
        }

        std::vector<int> failedDist(n, -1);
        std::queue<int> q;
        for (const auto node : failed) {
            if (node < 0 || node >= n) {
                continue;
            }

            q.push(node);
            failedDist[node] = 0;
        }

        while (!q.empty()) {
            auto cur = q.front();
            q.pop();

            if (failedDist[cur] == radius) {
                continue;
            }

            for (const auto neighbor : graph[cur]) {
                if (failedDist[neighbor] != -1) {
                    continue;
                }

                q.push(neighbor);
                failedDist[neighbor] = failedDist[cur] + 1;
            }
        }

        if (failedDist[start] != -1) {
            return {};
        }

        std::vector<int> dist(n, -1);
        

        q.push(start);
        dist[start] = 0;

        while (!q.empty()) {
            auto cur = q.front();
            q.pop();

            for (const auto neighbor : graph[cur]) {
                if (failedDist[neighbor] != -1 || dist[neighbor] != -1) {
                    continue;
                }

                q.push(neighbor);
                dist[neighbor] = dist[cur] + 1;
            }
        }

        std::vector<std::vector<int>> res;

        for (int i = 0; i < n; ++i) {
            if (dist[i] != -1) {
                res.push_back({i, dist[i]});
            }
        }

        return res;
    }
};

/*
Time Complexity: O(V + E)
Space Complexity: O(V + E)
*/