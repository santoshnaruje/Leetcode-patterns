/**
 *
 * Problem:
 * We are given a list of Jobs. Each job has a Start time, an End time, and a CPU
 * load when it is running. Our goal is to find the maximum CPU load at any time if
 * all the jobs are running on the same machine.
 *
 * Example 1:
 * Jobs: [[1,4,3], [2,5,4], [7,9,6]]
 * Output: 7
 * Explanation: Since [1,4,3] and [2,5,4] overlap, their maximum CPU load (3+4=7)
 * will be when both the jobs are running at the same time i.e., during the time
 * interval (2,4).
 *
 * Example 2:
 * Jobs: [[6,7,10], [2,4,11], [8,12,15]]
 * Output: 15
 * Explanation: None of the jobs overlap, therefore we will take the maximum load of
 * any job which is 15.
 *
 * Time: O(nlog(n))
 * Space: O(n) <- sorting and heap
 *
 * Note: this problem is exactly the same as 253_meeting-rooms-ii, check there for
 * detailed explanation. The only difference is: instead of the size of the container,
 * this problem needs to calculate the load of the all jobs in the containers. Keep
 * in mind, the container only stores the jobs which are overlapped.
 *
 * @param vector<vector<int>> jobs
 * @return int
 */
#include <vector>
#include <algorithm>
#include <queue>
#include <iostream>

using namespace std;

int maximumCPULoad(vector<vector<int>>& jobs) {
  // O(nlog(n))
  sort(jobs.begin(), jobs.end(), [](const vector<int>& a, const vector<int>& b) {
    return a[0] < b[0];
  });
  priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap; // min heap for (end, load)
  int maxLoad = 0;
  int currentLoad = 0;
  // O(n)
  for (int i = 0; i < jobs.size(); i++) {
    while (!minHeap.empty() && minHeap.top().first < jobs[i][0]) {
      // O(log(n))
      pair<int, int> top = minHeap.top();
      minHeap.pop();
      currentLoad -= top.second;
    }
    // O(log(n))
    minHeap.push({jobs[i][1], jobs[i][2]});
    currentLoad += jobs[i][2];
    maxLoad = max(maxLoad, currentLoad);
  }
  return maxLoad;
}

// Test
int main() {
  vector<vector<int>> jobs1 = {{1, 4, 3}, {2, 5, 4}, {7, 9, 6}};
  cout << maximumCPULoad(jobs1) << endl; // 7
  
  vector<vector<int>> jobs2 = {{6, 7, 10}, {2, 4, 11}, {8, 12, 15}};
  cout << maximumCPULoad(jobs2) << endl; // 15
  
  return 0;
}

