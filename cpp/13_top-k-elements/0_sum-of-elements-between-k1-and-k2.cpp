/**
 *
 * Problem:
 * Given an array, find the sum of all numbers between the K1'th and K2'th smallest
 * elements (not inclusive) of that array.
 *
 * Example 1:
 * Input: [1, 3, 12, 5, 15, 11], and K1=3, K2=6
 * Output: 23
 * Explanation: The 3rd smallest number is 5 and 6th smallest number 15. The sum of
 * numbers coming between 5 and 15 is 23 (11+12).
 *
 * Example 2:
 * Input: [3, 5, 8, 7], and K1=1, K2=4
 * Output: 12
 * Explanation: The sum of the numbers between the 1st smallest number (3) and the 4th
 * smallest number (8) is 12 (5+7).
 *
 *
 * Time: O((n + k2 - k1) log(k2))
 * Space: O(k2)
 *
 * @param vector<int> nums
 * @param int k1
 * @param int k2
 * @return int
 */
#include <vector>
#include <queue>
#include <iostream>

using namespace std;

int sumOfElementsBetweenK1AndK2(vector<int>& nums, int k1, int k2) {
  /**
   * Very similar as the problem 0_kth-smallest-element-in-an-array, here we need to
   * find the smallest k2 numbers in the array, so follow the same approach, use
   * maximum heap we can get the smallest k2 numbers in the heap, pop() `k2 - k1 -1`
   * numbers and then we can get the final sum.
   *
   * Note: the naive solution would be sort the array and do the sum calculation, which
   * will cost O(n log(n) + (k2 - k1)), which is slower than this approach.
   */
  priority_queue<int> maxHeap; // max heap
  // O(n log(k2))
  for (int i = 0; i < nums.size(); i++) {
    if (i < k2 - 1) {
      maxHeap.push(nums[i]);
    } else if (nums[i] < maxHeap.top()) {
      maxHeap.pop();
      maxHeap.push(nums[i]);
    }
  }
  int sum = 0;
  // O((k2 - k1) log(k2))
  int count = k2 - k1 - 1;
  while (count > 0 && !maxHeap.empty()) {
    sum += maxHeap.top();
    maxHeap.pop();
    count--;
  }
  return sum;
}

// Test
int main() {
  vector<int> nums1 = {1, 3, 12, 5, 15, 11};
  cout << sumOfElementsBetweenK1AndK2(nums1, 3, 6) << endl; // 23
  
  vector<int> nums2 = {3, 5, 8, 7};
  cout << sumOfElementsBetweenK1AndK2(nums2, 1, 4) << endl; // 12
  
  return 0;
}

