/**
 *
 * Problem:
 * Given an unsorted array of numbers, find Kth smallest number in it.
 *
 * Example 1:
 * Input: [1, 5, 12, 2, 11, 5], K = 3
 * Output: 5
 * Explanation: The 3rd smallest number is '5', as the first two smaller numbers are
 * [1, 2].
 *
 * Example 2:
 * Input: [1, 5, 12, 2, 11, 5], K = 4
 * Output: 5
 * Explanation: The 4th smallest number is '5', as the first three small numbers are
 * [1, 2, 5].
 *
 *
 * Time: O(n log(k))
 * Space: O(k) <- for heap
 *
 * @param vector<int> nums
 * @param int k
 * @return int
 */
#include <vector>
#include <queue>
#include <iostream>

using namespace std;

int findKthSmallestNumberWithHeap(vector<int>& nums, int k) {
  /**
   * Similar as problem 215_kth-largest-element-in-an-array, the difference here is we
   * want the Kth smallest number. So same idea then, when we iterate through the whole
   * array, we want to maintain the k smallest numbers in a separate "array", for the
   * remaining numbers:
   *  * if it's smaller than the largest number in the existing "array", it should be
   * part of the k smallest numbers group, so remove the largest number now in the
   * "array" and insert the new number.
   *  * if it's larger than the largest number in the existing "array", do nothing
   * because it won't be the k smallest numbers group as it's already larger than k
   * numbers.
   *
   * According to the above analysis, the "array" should be represented as maximum
   * heap as we need to access the maximum number quickly.
   *
   */
  priority_queue<int> maxHeap; // max heap
  for (int i = 0; i < nums.size(); i++) {
    if (i < k) {
      maxHeap.push(nums[i]);
    } else if (nums[i] < maxHeap.top()) {
      maxHeap.pop();
      maxHeap.push(nums[i]);
    }
  }
  return maxHeap.top();
}

// Test
int main() {
  vector<int> nums = {1, 5, 12, 2, 11, 5};
  cout << findKthSmallestNumberWithHeap(nums, 1) << endl; // 1
  cout << findKthSmallestNumberWithHeap(nums, 2) << endl; // 2
  cout << findKthSmallestNumberWithHeap(nums, 3) << endl; // 5
  cout << findKthSmallestNumberWithHeap(nums, 4) << endl; // 5
  cout << findKthSmallestNumberWithHeap(nums, 5) << endl; // 11
  cout << findKthSmallestNumberWithHeap(nums, 6) << endl; // 12
  
  return 0;
}

