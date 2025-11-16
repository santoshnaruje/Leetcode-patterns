/**
 *
 * Problem:
 * Topological Sort of a directed graph (a graph with unidirectional edges) is a linear
 * ordering of its vertices such that for every directed edge (U, V) from vertex U to
 * vertex V, U comes before V in the ordering. Given a directed graph, find the
 * topological ordering of its vertices.
 *
 * Related questions:
 * https://leetcode.com/problems/course-schedule/
 * https://leetcode.com/problems/course-schedule-ii/
 *
 * Example 1:
 * Input: Vertices=4, Edges=[3, 2], [3, 0], [2, 0], [2, 1]
 * Output: Following are the two valid topological sorts for the given graph:
 *  1) 3, 2, 0, 1
 *  2) 3, 2, 1, 0
 *
 * Example 2:
 * Input: Vertices=5, Edges=[4, 2], [4, 3], [2, 0], [2, 1], [3, 1]
 * Output: Following are all valid topological sorts for the given graph:
 *  1) 4, 2, 3, 0, 1
 *  2) 4, 3, 2, 0, 1
 *  3) 4, 3, 2, 1, 0
 *  4) 4, 2, 3, 1, 0
 *  5) 4, 2, 0, 3, 1
 *
 *
 * Time: O(V + E) V: count of vertices, E: length of edges
 * Space: O(V + E) <- for `graph` and `inDegrees`
 *
 * @param int vertices
 * @param vector<vector<int>> edges
 * @return vector<int>
 */
#include <vector>
#include <queue>
#include <iostream>

using namespace std;

vector<int> topologicalSort(int vertices, vector<vector<int>>& edges) {
  /**
   * Let's use Example 1 above for analysis, the graph is like:
   *                 3 -----> 2 ----> 1
   *                 |        |
   *                 |        |
   *                  --> 0 <--
   * To find the topological order for this graph, obviously we should start with
   * vertex whose in degree is 0, these kind of the vertices must come before others.
   *
   * Step 1: Build a graph with the input `vertices` and `edges`, and then find the
   * in degrees for all the vertices.
   *
   * So we start from these vertices with 0 in degree, but how to find next? We can
   * remove these vertices from the graph, for example, if we remove 3 in the above
   * graph, it will become:
   *                          2 ----> 1
   *                          |
   *                          |
   *                     0 <--
   *
   * Intuitively, 0 and 2 can be next, so basically we will update the in degrees
   * for all the vertices after removing 3, then keep finding the remaining vertices
   * with 0 in degree.
   *
   * Step 2: Remove the vertex with 0 in degree, update all in degrees and keep finding
   * next 0 in degree vertex, until all vertices are 0 in degree.
   *
   */
  vector<int> inDegrees(vertices, 0);
  vector<vector<int>> graph(vertices);
  
  // O(E)
  for (int i = 0; i < edges.size(); i++) {
    int parent = edges[i][0];
    int child = edges[i][1];
    graph[parent].push_back(child);
    inDegrees[child]++;
  }
  
  // O(V)
  queue<int> sources;
  for (int i = 0; i < inDegrees.size(); i++) {
    if (inDegrees[i] == 0) {
      sources.push(i);
    }
  }
  
  /**
   * O(V + E) each vertex will be push()/pop() once, and each edge will be visited
   * once to update in degrees array.
   */
  vector<int> result;
  while (!sources.empty()) {
    int source = sources.front();
    sources.pop();
    result.push_back(source);
    for (int child : graph[source]) {
      inDegrees[child]--;
      if (inDegrees[child] == 0) {
        sources.push(child);
      }
    }
  }
  
  /**
   * After the loop above, if the `result` doesn't contain all the vertices, then
   * there must a cycle in the graph, think about the graph below:
   *                 3 -----> 2 <-- 0 <--
   *                          |          |
   *                          |          |
   *                           ---> 1 ---
   * After the loop, `result` will only have 3.
   */
  if (result.size() != vertices) {
    return {};
  }
  
  return result;
}

// Test
int main() {
  vector<vector<int>> edges1 = {{3, 2}, {3, 0}, {2, 0}, {2, 1}};
  vector<int> result1 = topologicalSort(4, edges1);
  for (int val : result1) {
    cout << val << " ";
  }
  cout << endl; // [3, 2, 0, 1]
  
  return 0;
}

