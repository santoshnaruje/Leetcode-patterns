/**
 *
 * Problem:
 * Given an array of intervals, find the next interval of each interval. In a list of
 * intervals, for an interval `i` its next interval `j` will have the smallest
 * `start` greater than or equal to the `end` of `i`. Write a function to return an
 * array containing indices of the next interval of each input interval. If there is
 * no next interval of a given interval, return -1. It is given that none of the
 * intervals have the same start point.
 * https://leetcode.com/problems/find-right-interval/
 *
 * Example 1:
 * Input: Intervals [[2,3], [3,4], [5,6]]
 * Output: [1, 2, -1]
 * Explanation: The next interval of [2,3] is [3,4] having index 1. Similarly, the
 * next interval of [3,4] is [5,6] having index 2. There is no next interval for [5,
 * 6] hence we have -1.
 *
 * Example 2:
 * Input: Intervals [[3,4], [1,5], [4,6]]
 * Output: [2, -1, -1]
 * Explanation: The next interval of [3,4] is [4,6] which has index 2. There is no
 * next interval for [1,5] and [4,6].
 *
 *
 * Time: O(nlog(n))
 * Space: O(n)
 *
 * @param vector<vector<int>> intervals
 * @return vector<int>
 */
#include <vector>
#include <queue>
#include <algorithm>
#include <iostream>

using namespace std;

struct HeapItem {
  int value;
  int index;
  bool operator>(const HeapItem& other) const {
    return value > other.value;
  }
};

vector<int> findRightInterval(vector<vector<int>>& intervals) {
  /**
   * Why using 2 min heaps? For each interval, we need to find another interval
   * with the "smallest" start greater than its end. This requirement indicates
   * at least we need a min heap for interval start. Then what about interval end
   * heap? The logic here is: for each interval in the end heap, we are trying to
   * pop() items in the start heap until we find the 1st interval whose start is
   * larger than the end, that interval will be the the target interval for the end
   * interval, then we start to process the next end interval, if the next interval
   * has smaller end, then its targeted interval in the start heap might be pop()
   * already, so we need to start from the smallest interval end, this also requires
   * a min heap for interval end.
   */
  priority_queue<HeapItem, vector<HeapItem>, greater<HeapItem>> minStartHeap;
  priority_queue<HeapItem, vector<HeapItem>, greater<HeapItem>> minEndHeap;

  // Time: O(n * log(n))
  for (int i = 0; i < intervals.size(); i++) {
    HeapItem startItem = {intervals[i][0], i};
    minStartHeap.push(startItem);
    HeapItem endItem = {intervals[i][1], i};
    minEndHeap.push(endItem);
  }

  vector<int> result(intervals.size(), -1);
  // Time: O(n * log(n))
  while (!minEndHeap.empty()) {
    HeapItem end = minEndHeap.top();
    minEndHeap.pop();
    /**
     * The main logic here is for each interval end, make sure the interval
     * start heap always contains all the valid results, then the top one is the
     * optimal result we need.
     */
    while (!minStartHeap.empty() && minStartHeap.top().value < end.value) {
      minStartHeap.pop();
    }
    if (minStartHeap.empty()) {
      break;
    }
    result[end.index] = minStartHeap.top().index;
  }
  return result;
}

// Test
int main() {
  vector<vector<int>> intervals1 = {{2, 3}, {3, 4}, {5, 6}};
  vector<int> result1 = findRightInterval(intervals1);
  for (int val : result1) {
    cout << val << " ";
  }
  cout << endl; // [1, 2, -1]
  
  vector<vector<int>> intervals2 = {{3, 4}, {1, 5}, {4, 6}};
  vector<int> result2 = findRightInterval(intervals2);
  for (int val : result2) {
    cout << val << " ";
  }
  cout << endl; // [2, -1, -1]
  
  return 0;
}

