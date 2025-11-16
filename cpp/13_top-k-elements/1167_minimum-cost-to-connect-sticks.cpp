/**
 *
 * Problem:
 * Given N sticks with different lengths, we need to connect these sticks into one big
 * rope with minimum cost. The cost of connecting two sticks is equal to the sum of
 * their lengths.
 * https://leetcode.com/problems/minimum-cost-to-connect-sticks/ (subscription)
 *
 * Example 1:
 * Input: [1, 3, 11, 5]
 * Output: 33
 * Explanation: First connect 1+3(=4), then 4+5(=9), and then 9+11(=20). So the total
 * cost is 33 (4+9+20)
 *
 * Example 2:
 * Input: [3, 4, 5, 6]
 * Output: 36
 * Explanation: First connect 3+4(=7), then 5+6(=11), 7+11(=18). Total cost is
 * 36 (7+11+18)
 *
 *
 * Time: O(n) + O(n log(n))
 * Space: O(n) <- for heap
 *
 * @param vector<int> sticks
 * @return int
 */
#include <vector>
#include <queue>
#include <iostream>

using namespace std;

int findMinCostToConnectSticks(vector<int>& sticks) {
  priority_queue<int, vector<int>, greater<int>> minHeap; // min heap
  // O(n) for constructing heap
  for (int stick : sticks) {
    minHeap.push(stick);
  }
  int cost = 0;
  /**
   * To solve this problems, basically we need to always choose the 2 smallest
   * numbers in the array, and push the sum back to array, again to choose 2 smallest
   * numbers.
   *
   * Why use minimum heap here? Every time we get a sum of the two smallest numbers,
   * we need to compare the remaining numbers with this sum and get the 2 smallest
   * numbers. So minimum heap is the most efficient data structure for this purpose.
   */
  while (minHeap.size() > 1) {
    /**
     * For each loop, we pop() 2 numbers and push() back 1 number, so basically the
     * loop with run N times for the whole array, the time complexity will be
     * O(n * 3 * log(n)) => O(n log(n))
     */
    // 2 x O(log(n))
    int sum = minHeap.top();
    minHeap.pop();
    sum += minHeap.top();
    minHeap.pop();
    cost += sum;
    if (!minHeap.empty()) {
      // O(log(n))
      minHeap.push(sum);
    }
  }
  return cost;
}

// Test
int main() {
  vector<int> sticks1 = {1, 3, 11, 5};
  cout << findMinCostToConnectSticks(sticks1) << endl; // 33
  
  vector<int> sticks2 = {3, 4, 5, 6};
  cout << findMinCostToConnectSticks(sticks2) << endl; // 36
  
  return 0;
}

