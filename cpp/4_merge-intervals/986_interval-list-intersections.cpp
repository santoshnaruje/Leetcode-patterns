/**
 *
 * Problem:
 * Given two lists of intervals, find the intersection of these two lists. Each list
 * consists of disjoint intervals sorted on their start time.
 * https://leetcode.com/problems/interval-list-intersections/
 *
 * Example 1:
 * Input: arr1=[[1, 3], [5, 6], [7, 9]], arr2=[[2, 3], [5, 7]]
 * Output: [2, 3], [5, 6], [7, 7]
 * Explanation: The output list contains the common intervals between the two lists.
 *
 * Example 2:
 * Input: arr1=[[1, 3], [5, 7], [9, 12]], arr2=[[5, 10]]
 * Output: [5, 7], [9, 10]
 * Explanation: The output list contains the common intervals between the two lists.
 *
 * Time: O(m + n)
 * Space: O(1)
 *
 * @param vector<vector<int>> intervals1
 * @param vector<vector<int>> intervals2
 * @return vector<vector<int>>
 */
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

vector<vector<int>> intervalIntersection(vector<vector<int>>& intervals1, vector<vector<int>>& intervals2) {
  vector<vector<int>> result;
  int i = 0;
  int j = 0;
  while (i < intervals1.size() && j < intervals2.size()) {
    /**
     * This condition here is equivalent to:
     * !( intervals1[i][1] < intervals2[j][0] || intervals2[j][1] < intervals1[i][0] )
     * which is, `not (two intervals do not overlap)` => "two intervals overlap"
     */
    if (
      intervals1[i][1] >= intervals2[j][0] &&
      intervals2[j][1] >= intervals1[i][0]
    ) {
      result.push_back({
        max(intervals1[i][0], intervals2[j][0]),
        min(intervals1[i][1], intervals2[j][1])
      });
    }
    /**
     * Regardless of overlap/not overlap, we can always move on to next one, the
     * strategy here is to move the one which finishes earlier (smaller end), because
     * the other one (larger end) is still possible to overlap with next one.
     *
     * If the two intervals do not overlap, this move strategy here is to skip the
     * intervals which are not possible to overlap with others, e.g.
     * intervals1[i] -> [1, 2], intervals2[j] -> [5, 6], intervals1[i] needs to be
     * skipped.
     */
    if (intervals1[i][1] < intervals2[j][1]) {
      i++;
    } else {
      j++;
    }
  }
  return result;
}

// Test
int main() {
  vector<vector<int>> intervals1_1 = {{1, 3}, {5, 6}, {7, 9}};
  vector<vector<int>> intervals2_1 = {{2, 3}, {5, 7}};
  vector<vector<int>> result1 = intervalIntersection(intervals1_1, intervals2_1);
  for (auto& interval : result1) {
    cout << "[" << interval[0] << "," << interval[1] << "] ";
  }
  cout << endl; // [[2, 3], [5, 6], [7, 7]]
  
  vector<vector<int>> intervals1_2 = {{1, 3}, {5, 7}, {9, 12}};
  vector<vector<int>> intervals2_2 = {{5, 10}};
  vector<vector<int>> result2 = intervalIntersection(intervals1_2, intervals2_2);
  for (auto& interval : result2) {
    cout << "[" << interval[0] << "," << interval[1] << "] ";
  }
  cout << endl; // [[5, 7], [9, 10]]
  
  return 0;
}

