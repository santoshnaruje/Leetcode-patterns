/**
 *
 * Problem:
 * Given an array of numbers sorted in ascending order, find the range of a given
 * number "key". The range of the "key" will be the first and last position of the
 * "key" in the array. Write a function to return the range of the "key". If the
 * "key" is not present return [-1, -1].
 *
 * Example 1:
 * Input: [4, 6, 6, 6, 9], key = 6
 * Output: [1, 3]
 *
 * Example 2:
 * Input: [1, 3, 8, 10, 15], key = 12
 * Output: [-1, -1]
 *
 *
 * Time: O(log n)
 * Space: O(1)
 *
 * @param vector<int> nums
 * @param int key
 * @return vector<int>
 */
#include <vector>
#include <iostream>

using namespace std;

vector<int> findNumberRange(vector<int>& nums, int key) {
  int start1 = 0;
  int end1 = nums.size();
  while (start1 < end1) {
    int middle1 = start1 + (end1 - start1) / 2;
    if (nums[middle1] >= key) {
      end1 = middle1;
    } else {
      start1 = middle1 + 1;
    }
  }
  /**
   * `start1` is the smallest index which can satisfy `nums[middle1] >= key`, e.g.
   * the first position of the `key`. If it's not equal to key, which means the `key`
   * is not existed.
   */
  if (start1 >= nums.size() || nums[start1] != key) {
    return {-1, -1};
  }
  /**
   * If the next index of `start1` is not equal to `key`, which mean `key` is unique
   * in the array, we can return directly.
   */
  if (start1 + 1 >= nums.size() || nums[start1 + 1] != key) {
    return {start1, start1};
  }

  int start2 = 0;
  int end2 = nums.size();
  while (start2 < end2) {
    int middle2 = start2 + (end2 - start2) / 2;
    if (nums[middle2] > key) {
      end2 = middle2;
    } else {
      start2 = middle2 + 1;
    }
  }
  /**
   * `start2` is the smallest index which can satisfy `nums[middle2] > key`, e.g.
   * the first position which is greater than `key`, so `start2 - 1` is the last
   * position of the `key`.
   */
  return {start1, start2 - 1};
}

// Test
int main() {
  vector<int> nums1 = {4, 6, 6, 6, 9};
  vector<int> result1 = findNumberRange(nums1, 6);
  cout << "[" << result1[0] << ", " << result1[1] << "]" << endl; // [1, 3]
  
  vector<int> nums2 = {1, 3, 8, 10, 15};
  vector<int> result2 = findNumberRange(nums2, 12);
  cout << "[" << result2[0] << ", " << result2[1] << "]" << endl; // [-1, -1]
  
  vector<int> nums3 = {1, 3, 8, 10, 15};
  vector<int> result3 = findNumberRange(nums3, 10);
  cout << "[" << result3[0] << ", " << result3[1] << "]" << endl; // [3, 3]
  
  return 0;
}

