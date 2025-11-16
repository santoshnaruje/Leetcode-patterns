/**
 *
 * Problem:
 * Given an array of integers and an integer k. Find the least number of unique
 * integers after removing exactly k elements.
 * https://leetcode.com/problems/least-number-of-unique-integers-after-k-removals/
 *
 * Example 1:
 * Input: arr = [5,5,4], k = 1
 * Output: 1
 * Explanation: Remove the single 4, only 5 is left.
 *
 * Example 2:
 * Input: arr = [4,3,1,1,3,3,2], k = 3
 * Output: 2
 * Explanation: Remove 4, 2 and either one of the two 1s or three 3s. 1 and 3 will be
 * left.
 *
 *
 * Time: O((m + k) log(m)) <- `m` is the count of non-distinct numbers in the array,
 * the maximum value of `m` is `n/2` (when all numbers in the original array are distinct)
 * Space: O(n)
 *
 * @param vector<int> nums
 * @param int k
 * @return int
 */
#include <vector>
#include <queue>
#include <unordered_map>
#include <iostream>

using namespace std;

int findLeastNumberOfUniqueIntegersAfterRemovingKElements(vector<int>& nums, int k) {
  if (nums.size() <= k) {
    return 0;
  }

  unordered_map<int, int> countMap;
  for (int num : nums) {
    countMap[num]++;
  }
  int uniqueIntegersCount = 0;
  priority_queue<int, vector<int>, greater<int>> minHeap; // min heap by count
  for (auto& entry : countMap) {
    if (entry.second == 1) {
      uniqueIntegersCount++;
    } else {
      minHeap.push(entry.second);
    }
  }
  /**
   * Similar as the problem 0_maximum-distinct-elements-after-removing-k-elements,
   * the only difference is this problem wants to get the least number after removing.
   * So the strategy is a bit different, we should remove the distinct numbers first
   * because they will decrease the final result directly by removing one. After that
   * we remove the less frequent elements completely (not `count - 1` because we want
   * the least number).
   */
  if (k <= uniqueIntegersCount) {
    /**
     * `k <= uniqueIntegersCount` means we don't even have enough k to remove distinct
     * numbers, so no need to handle the heap, return directly here.
     */
    return minHeap.size() + (uniqueIntegersCount - k);
  }

  // removing all distinct numbers first
  k -= uniqueIntegersCount;
  while (k > 0 && !minHeap.empty()) {
    int count = minHeap.top();
    minHeap.pop();
    k -= count;
  }
  /**
   * `k === 0` means the last popped number from the heap just use up all the remaining k,
   * so the heap size should be the result.
   */
  if (k == 0) {
    return minHeap.size();
  }
  /**
   * Otherwise k must be `k < 0` cause `k > 0` means we don't have enough elements in
   * the original array for removing, that will be handled the line 31 above directly.
   * `k < 0` here means the last popped number is not completely removed, that's why
   * we plus 1 here.
   */
  return minHeap.size() + 1;
}

// Test
int main() {
  vector<int> nums1 = {5, 5, 4};
  cout << findLeastNumberOfUniqueIntegersAfterRemovingKElements(nums1, 1) << endl; // 1
  
  vector<int> nums2 = {4, 3, 1, 1, 3, 3, 2};
  cout << findLeastNumberOfUniqueIntegersAfterRemovingKElements(nums2, 3) << endl; // 2
  
  return 0;
}

