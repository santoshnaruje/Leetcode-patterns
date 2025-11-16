/**
 *
 * Problem:
 * Given an array of numbers sorted in ascending order, find the element in the array
 * that has the minimum difference with the given key.
 *
 * Example 1:
 * Input: [4, 6, 10], key = 7
 * Output: 6
 * Explanation: The difference between the key '7' and '6' is minimum than any other
 * number in the array
 *
 * Example 2:
 * Input: [4, 6, 10], key = 4
 * Output: 4
 *
 *
 * Time: O(log n)
 * Space: O(1)
 *
 * @param vector<int> nums
 * @param int key
 * @return int
 */
#include <vector>
#include <climits>
#include <iostream>

using namespace std;

int findMinimumDifferentElement(vector<int>& nums, int key) {
  int start = 0;
  int end = nums.size();
  while (start < end) {
    int middle = start + (end - start) / 2;
    if (nums[middle] >= key) {
      if (nums[middle] == key) {
        return key;
      }
      end = middle;
    } else {
      start = middle + 1;
    }
  }
  /**
   * Follow the traditional binary search method above, after getting `start`, we want
   * to check the following scenarios:
   *  * if `start` is out of range (e.g. `key` is larger than the largest number
   * in array), then the last number is the answer
   *  * if `key` is not existed, since `start` is the new inserted position, we need to
   * check its previous number and next number to see whose difference is smaller.
   *
   */
  if (start == nums.size()) {
    return nums[nums.size() - 1];
  }
  // if `start == 0` we treat the `prev` as INT_MIN, so it won't be chosen.
  int prev = start > 0 ? nums[start - 1] : INT_MIN;
  int next = nums[start];
  if (key - prev < next - key) {
    return prev;
  }
  return next;
}

// Test
int main() {
  vector<int> nums1 = {4, 6, 10};
  cout << findMinimumDifferentElement(nums1, 7) << endl; // 6
  
  vector<int> nums2 = {4, 6, 10};
  cout << findMinimumDifferentElement(nums2, 4) << endl; // 4
  
  vector<int> nums3 = {4, 6, 10};
  cout << findMinimumDifferentElement(nums3, 17) << endl; // 10
  
  vector<int> nums4 = {4, 6, 10};
  cout << findMinimumDifferentElement(nums4, 3) << endl; // 4
  
  vector<int> nums5 = {1, 3, 8, 10, 15};
  cout << findMinimumDifferentElement(nums5, 12) << endl; // 10
  
  return 0;
}

