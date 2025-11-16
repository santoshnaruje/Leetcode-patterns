/**
 *
 * Problem:
 * Given a sequence originalSeq and an array of sequences, write a method to find if
 * originalSeq can be uniquely reconstructed from the array of sequences. Unique
 * reconstruction means that we need to find if originalSeq is the only sequence such that
 * all sequences in the array are subsequences of it.
 * https://leetcode.com/problems/sequence-reconstruction/ (subscription)
 *
 * Example 1:
 * Input: originalSeq: [1, 2, 3, 4], seqs: [[1, 2], [2, 3], [3, 4]]
 * Output: true
 * Explanation: The sequences [1, 2], [2, 3], and [3, 4] can uniquely reconstruct
 * [1, 2, 3, 4], in other words, all the given sequences uniquely define the order of
 * numbers in the 'originalSeq'.
 *
 * Example 2:
 * Input: originalSeq: [1, 2, 3, 4], seqs: [[1, 2], [2, 3], [2, 4]]
 * Output: false
 * Explanation: The sequences [1, 2], [2, 3], and [2, 4] cannot uniquely reconstruct
 * [1, 2, 3, 4]. There are two possible sequences we can construct from the given
 * sequences:
 *  1) [1, 2, 3, 4]
 *  2) [1, 2, 4, 3]
 *
 *
 * Time: O(V + N) V: the node count of `originalSeq`, N: all numbers in `sequences`
 * Space: O(V + N) <- for `graph` and `result`
 *
 * @param vector<int> originalSeq
 * @param vector<vector<int>> sequences
 * @return bool
 */
#include <vector>
#include <queue>
#include <unordered_map>
#include <iostream>

using namespace std;

bool canReconstructUniqueSequence(vector<int>& originalSeq, vector<vector<int>>& sequences) {
  /**
   * Similar as the problem 0_topological-sort, the idea here is try to get a sequence
   * order via the `sequences` (edges), while constructing the order, we need to make
   * sure 2 things are happening:
   *  1. there's only one node in `sources` (whose in degree is 0), cause if there are
   * multiple nodes, the sequence won't be unique (consider 0_all-tasks-scheduling-order)
   *  2. once there's a new node added to the result order sequence, compare it with
   * the same index in the `originalSeq` to make sure they are the same
   * If and only if the above 2 conditions are met, the result order sequence can be
   * unique.
   */
  // use map here because we don't know how many vertices are there in `sequences`
  unordered_map<int, vector<int>> graph;
  unordered_map<int, int> inDegrees;
  
  // O(n) n: the count of all numbers in the `sequences`
  for (int i = 0; i < sequences.size(); i++) {
    if (sequences[i].size() == 1) {
      /**
       * Sometimes there's only one vertex in the sequence, we need to handle
       * that gracefully here, e.g. add it into `graph` and set its in-degree
       * to 0.
       */
      if (graph.find(sequences[i][0]) == graph.end()) {
        graph[sequences[i][0]] = vector<int>();
        inDegrees[sequences[i][0]] = 0;
      }
    }
    // every pair can generate an edge
    for (int j = 0; j < sequences[i].size() - 1; j++) {
      int parent = sequences[i][j];
      int child = sequences[i][j + 1];
      /**
       * Since `graph` and `inDegrees` are both map, we need to initialize
       * both of the `parent` vertex as well as the `child` vertex.
       */
      if (graph.find(parent) == graph.end()) {
        graph[parent] = vector<int>();
        inDegrees[parent] = 0;
      }
      if (graph.find(child) == graph.end()) {
        graph[child] = vector<int>();
        inDegrees[child] = 0;
      }
      graph[parent].push_back(child);
      inDegrees[child]++;
    }
  }
  
  queue<int> sources;
  // O(V)
  for (auto& entry : inDegrees) {
    if (entry.second == 0) {
      sources.push(entry.first);
    }
    // early exit
    if (sources.size() > 1) {
      return false;
    }
  }
  
  vector<int> result;
  // O(V + E) E <= N because every pair can generate an edge
  while (!sources.empty()) {
    // result won't be unique if there are multiple sources
    if (sources.size() > 1) {
      return false;
    }
    int node = sources.front();
    sources.pop();
    result.push_back(node);
    /**
     * Return false immediately:
     *  * if the current length is already longer than the original sequence
     *  * if the node is not the same as the original sequence
     */
    int curLen = result.size() - 1;
    if (curLen >= originalSeq.size() || result[curLen] != originalSeq[curLen]) {
      return false;
    }
    for (int child : graph[node]) {
      inDegrees[child]--;
      if (inDegrees[child] == 0) {
        sources.push(child);
      }
    }
  }
  /**
   * Remember to check this after the loop end, because there might not be enough
   * edges to construct the original sequence, e.g.
   *  * originalSeq = [1, 2, 3, 4], sequences = [ [1, 2], [2, 3] ]
   * Or there might be too many additional non-connected edges, e.g.
   *  * originalSeq = [1], sequences = [ [1], [2, 3] [3, 2] ]
   */
  return result.size() == originalSeq.size() && result.size() == graph.size();
}

// Test
int main() {
  vector<int> originalSeq1 = {1, 2, 3, 4};
  vector<vector<int>> sequences1 = {{1, 2}, {2, 3}, {3, 4}};
  cout << (canReconstructUniqueSequence(originalSeq1, sequences1) ? "true" : "false") << endl; // true
  
  vector<int> originalSeq2 = {1, 2, 3, 4};
  vector<vector<int>> sequences2 = {{1, 2}, {2, 3}, {2, 4}};
  cout << (canReconstructUniqueSequence(originalSeq2, sequences2) ? "true" : "false") << endl; // false
  
  return 0;
}

