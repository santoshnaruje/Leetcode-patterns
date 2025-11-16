/**
 *
 * Problem:
 * Given a list of intervals representing the start and end time of 'N' meetings, find
 * the minimum number of rooms required to hold all the meetings.
 * https://leetcode.com/problems/meeting-rooms-ii/ (subscription)
 *
 * Example 1:
 * Meetings: [[1,4], [2,5], [7,9]]
 * Output: 2
 * Explanation: Since [1,4] and [2,5] overlap, we need two rooms to hold these two
 * meetings. [7,9] can occur in any of the two rooms later.
 *
 * Example 2:
 * Meetings: [[6,7], [2,4], [8,12]]
 * Output: 1
 * Explanation: None of the meetings overlap, therefore we only need one room to hold
 * all meetings.
 *
 * Time: O(nlog(n))
 * Space: O(n) <- for sorting and the heap
 *
 * @param vector<vector<int>> meetings
 * @return int
 */
#include <vector>
#include <algorithm>
#include <queue>
#include <iostream>

using namespace std;

int minimumMeetingRooms(vector<vector<int>>& meetings) {
  /**
   * The key point of solving this problem is: maintain a meeting container,
   * which only contains the meetings which conflict with each other (overlap),
   * every time a new meeting is coming, compare the meetings in the container
   * with the new meeting, the meetings already finish (whose end is less than
   * the new meeting start) can be removed from the container, the maximum size
   * of the container is the minimum meeting rooms we need.
   *
   * What data structure should we use for this container? Since we need to pop
   * the smallest end every time, and we need to do remove/insert very often,
   * after removing/inserting, the minimum end order needs to be maintained
   * correctly. So "minimum heap" is the best data structure.
   */
  // O(nlog(n))
  sort(meetings.begin(), meetings.end(), [](const vector<int>& a, const vector<int>& b) {
    return a[0] < b[0];
  });
  priority_queue<int, vector<int>, greater<int>> minHeap; // min heap for end times
  int minMeetingRooms = 1;
  // O(n)
  for (int i = 0; i < meetings.size(); i++) {
    while (!minHeap.empty() && minHeap.top() <= meetings[i][0]) {
      // O(log(n))
      minHeap.pop();
    }
    // O(log(n))
    minHeap.push(meetings[i][1]);
    minMeetingRooms = max(minMeetingRooms, (int)minHeap.size());
  }
  return minMeetingRooms;
}

// Test
int main() {
  vector<vector<int>> meetings1 = {{1, 4}, {2, 5}, {7, 9}};
  cout << minimumMeetingRooms(meetings1) << endl; // 2
  
  vector<vector<int>> meetings2 = {{6, 7}, {2, 4}, {8, 12}};
  cout << minimumMeetingRooms(meetings2) << endl; // 1
  
  return 0;
}

