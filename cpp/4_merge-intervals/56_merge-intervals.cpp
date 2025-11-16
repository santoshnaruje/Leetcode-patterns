/**
 *
 * Problem:
 * Given a list of intervals, merge all the overlapping intervals to produce a list
 * that has only mutually exclusive intervals.
 * https://leetcode.com/problems/merge-intervals/
 *
 * Example 1:
 * Intervals: [[1,4], [2,5], [7,9]]
 * Output: [[1,5], [7,9]]
 * Explanation: Since the first two intervals [1,4] and [2,5] overlap, we merged them
 * into one [1,5].
 *
 * Example 2:
 * Intervals: [[6,7], [2,4], [5,9]]
 * Output: [[2,4], [5,9]]
 * Explanation: Since the intervals [6,7] and [5,9] overlap, we merged them into one
 * [5,9].
 *
 * Time: O(nlog(n))
 * Space: O(n) <- sorting
 *
 * @param vector<vector<int>> intervals
 * @return vector<vector<int>>
 */
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

vector<vector<int>> mergeIntervals(vector<vector<int>>& intervals) {
  if (intervals.empty()) {
    return {};
  }

  // sort the intervals by their start O(nlog(n))
  sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b) {
    return a[0] < b[0];
  });

  vector<vector<int>> result;
  result.push_back(intervals[0]);
  // O(n)
  for (int i = 1; i < intervals.size(); i++) {
    vector<int>& lastInterval = result.back();
    vector<int>& newInterval = intervals[i];
    if (newInterval[0] <= lastInterval[1]) {
      // overlap
      lastInterval[1] = max(lastInterval[1], newInterval[1]);
    } else {
      // do not overlap
      result.push_back(newInterval);
    }
  }

  return result;
}

// Test
int main() {
  vector<vector<int>> intervals1 = {{1, 4}, {2, 5}, {7, 9}};
  vector<vector<int>> result1 = mergeIntervals(intervals1);
  for (auto& interval : result1) {
    cout << "[" << interval[0] << "," << interval[1] << "] ";
  }
  cout << endl; // [[1,5], [7,9]]
  
  vector<vector<int>> intervals2 = {{6, 7}, {2, 4}, {5, 9}};
  vector<vector<int>> result2 = mergeIntervals(intervals2);
  for (auto& interval : result2) {
    cout << "[" << interval[0] << "," << interval[1] << "] ";
  }
  cout << endl; // [[2,4], [5,9]]
  
  return 0;
}

