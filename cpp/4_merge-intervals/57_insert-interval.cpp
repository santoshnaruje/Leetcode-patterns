/**
 *
 * Problem:
 * Given a list of non-overlapping intervals sorted by their start time, insert a
 * given interval at the correct position and merge all necessary intervals to
 * produce a list that has only mutually exclusive intervals.
 * https://leetcode.com/problems/insert-interval/
 *
 * Example 1:
 * Input: Intervals=[[1,3], [5,7], [8,12]], New Interval=[4,6]
 * Output: [[1,3], [4,7], [8,12]]
 * Explanation: After insertion, since [4,6] overlaps with [5,7], we merged them into
 * one [4,7].
 *
 * Example 2:
 * Input: Intervals=[[1,3], [5,7], [8,12]], New Interval=[4,10]
 * Output: [[1,3], [4,12]]
 * Explanation: After insertion, since [4,10] overlaps with [5,7] & [8,12], we merged
 * them into [4,12].
 *
 * Time: O(n)
 * Space: O(1)
 *
 * @param vector<vector<int>> intervals
 * @param vector<int> newInterval
 * @return vector<vector<int>>
 */
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

vector<vector<int>> insertInterval(vector<vector<int>>& intervals, vector<int>& newInterval) {
  vector<vector<int>> result;
  /**
   * Only the intervals meets intervals[i][1] >= newInterval[0] or
   * intervals[i][0] <= newInterval[1] can be overlapped with the
   * newInterval, in addition, all these overlapped intervals will
   * be combined into one interval.
   */
  int i = 0;
  while (i < intervals.size() && intervals[i][1] < newInterval[0]) {
    result.push_back(intervals[i]);
    i++;
  }
  vector<int> combinedInterval = newInterval;
  while (i < intervals.size() && intervals[i][0] <= newInterval[1]) {
    combinedInterval = {
      min(combinedInterval[0], intervals[i][0]),
      max(combinedInterval[1], intervals[i][1])
    };
    i++;
  }
  result.push_back(combinedInterval);
  while (i < intervals.size()) {
    result.push_back(intervals[i]);
    i++;
  }

  return result;
}

// Test
int main() {
  vector<vector<int>> intervals1 = {{1, 3}, {5, 7}, {8, 12}};
  vector<int> newInterval1 = {4, 6};
  vector<vector<int>> result1 = insertInterval(intervals1, newInterval1);
  for (auto& interval : result1) {
    cout << "[" << interval[0] << "," << interval[1] << "] ";
  }
  cout << endl; // [[1,3], [4,7], [8,12]]
  
  vector<vector<int>> intervals2 = {{1, 3}, {5, 7}, {8, 12}};
  vector<int> newInterval2 = {4, 10};
  vector<vector<int>> result2 = insertInterval(intervals2, newInterval2);
  for (auto& interval : result2) {
    cout << "[" << interval[0] << "," << interval[1] << "] ";
  }
  cout << endl; // [[1,3], [4,12]]
  
  return 0;
}

