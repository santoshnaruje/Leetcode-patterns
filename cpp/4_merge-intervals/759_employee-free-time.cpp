/**
 *
 * Problem:
 * For K employees, we are given a list of intervals representing the working hours
 * of each employee. Our goal is to find out if there is a free interval that is
 * common to all employees. You can assume that each list of employee working hours
 * is sorted on the start time.
 * https://leetcode.com/problems/employee-free-time/ (subscription)
 *
 * Example 1:
 * Input: Employee Working Hours=[[[1,3], [5,6]], [[2,3], [6,8]]]
 * Output: [3,5]
 * Explanation: Both the employees are free between [3,5].
 *
 * Example 2:
 * Input: Employee Working Hours=[[[1,3], [9,12]], [[2,4]], [[6,8]]]
 * Output: [4,6], [8,9]
 * Explanation: All employees are free between [4,6] and [8,9].
 *
 * Time: O(nlog(k)) <- n is the number of the total intervals
 * Space: O(k) <- heap
 *
 * @param vector<vector<vector<int>>> schedules
 * @return vector<vector<int>>
 */
#include <vector>
#include <queue>
#include <iostream>

using namespace std;

vector<vector<int>> findEmployeeFreeTime(vector<vector<vector<int>>>& schedules) {
  if (schedules.empty()) {
    return {};
  }

  /**
   * For this problem, the naive way is to combine all the intervals into
   * one and sort them by the start (smaller start comes first), and then
   * [lastIntervalEnd, nextIntervalStart] is the free time we want.
   *
   * This is pretty similar as the "merge K ordered arrays" problem:
   * the most efficient solution is to maintain a minimum heap, first
   * insert all arrays' 1st item into the heap, the heap top is the smallest
   * item, then remove the heap top, and insert the next item which belongs
   * to the same array as the removed item, keep doing this remove/insert
   * until the heap is empty.
   *
   * Similarly, for this problem, we first insert all the schedules' 1st
   * interval into the heap (together with the employee index and its array
   * index, so we know which one to insert after it's removed), instead of
   * finding one smaller start interval each time, we need to find two
   * intervals, because what we want is to always merge the two smallest
   * start intervals.
   */
  struct HeapItem {
    vector<int> interval;
    int employeeIdx;
    int intervalIdx;
    bool operator>(const HeapItem& other) const {
      return interval[0] > other.interval[0];
    }
  };
  
  priority_queue<HeapItem, vector<HeapItem>, greater<HeapItem>> minHeap;
  // O(k)
  for (int i = 0; i < schedules.size(); i++) {
    // O(log(k))
    minHeap.push({schedules[i][0], i, 0});
  }

  vector<vector<int>> result;
  vector<int>* lastSchedule = nullptr;
  // O(nlog(k)) <- every interval is being inserted and removed
  while (!minHeap.empty()) {
    HeapItem currentSchedule = minHeap.top();
    minHeap.pop();
    if (lastSchedule) {
      if (currentSchedule.interval[0] > (*lastSchedule)[1]) {
        // no overlap, record the free time
        result.push_back({(*lastSchedule)[1], currentSchedule.interval[0]});
      }
      /**
       * Regardless of overlap or not, always use the interval with larger
       * end as the `lastInterval`, because we need to use `lastInterval` to
       * compare with the next smaller start interval to get the possible free
       * time.
       */
      if (currentSchedule.interval[1] > (*lastSchedule)[1]) {
        *lastSchedule = currentSchedule.interval;
      }
    } else {
      lastSchedule = new vector<int>(currentSchedule.interval);
    }

    vector<vector<int>>& employeeSchedule = schedules[currentSchedule.employeeIdx];
    if (currentSchedule.intervalIdx + 1 < employeeSchedule.size()) {
      minHeap.push({
        employeeSchedule[currentSchedule.intervalIdx + 1],
        currentSchedule.employeeIdx,
        currentSchedule.intervalIdx + 1
      });
    }
  }
  
  if (lastSchedule) {
    delete lastSchedule;
  }
  
  return result;
}

// Test
int main() {
  vector<vector<vector<int>>> schedules1 = {
    {{1, 3}, {5, 6}},
    {{2, 3}, {6, 8}}
  };
  vector<vector<int>> result1 = findEmployeeFreeTime(schedules1);
  for (auto& interval : result1) {
    cout << "[" << interval[0] << "," << interval[1] << "] ";
  }
  cout << endl; // [[3, 5]]
  
  vector<vector<vector<int>>> schedules2 = {
    {{1, 3}, {9, 12}},
    {{2, 4}},
    {{6, 8}}
  };
  vector<vector<int>> result2 = findEmployeeFreeTime(schedules2);
  for (auto& interval : result2) {
    cout << "[" << interval[0] << "," << interval[1] << "] ";
  }
  cout << endl; // [[4, 6], [8, 9]]
  
  return 0;
}

