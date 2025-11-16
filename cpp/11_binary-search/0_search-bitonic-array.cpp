/**
 *
 * Problem:
 * Given a Bitonic array, find if a given 'key' is present in it. An array is considered
 * bitonic if it is monotonically increasing and then monotonically decreasing.
 * Monotonically increasing or decreasing means that for any index i in the array
 * `arr[i] != arr[i+1]`. Write a function to return the index of the 'key'. If the 'key'
 * is not present, return -1.
 *
 * Example 1:
 * Input: [1, 3, 8, 4, 3], key=4
 * Output: 3
 *
 * Example 2:
 * Input: [3, 8, 3, 1], key=8
 * Output: 1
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
#include <iostream>

using namespace std;

int searchBitonicArray(vector<int>& nums, int key) {
  // find the maximum in the bitonic with 162_bitonic-array-maximum
  int start = 0;
  int end = nums.size();
  while (start < end) {
    int middle = start + (end - start) / 2;
    if (middle == nums.size() - 1 || nums[middle] > nums[middle + 1]) {
      end = middle;
    } else {
      start = middle + 1;
    }
  }
  // start is the maximum value index
  int maxIndex = start;
  if (nums[maxIndex] == key) {
    return maxIndex;
  }
  if (nums[maxIndex] < key) {
    return -1;
  }
  // binary search between [0, max) - ascending
  start = 0;
  end = maxIndex;
  while (start < end) {
    int middle = start + (end - start) / 2;
    if (nums[middle] >= key) {
      end = middle;
    } else {
      start = middle + 1;
    }
  }
  if (start < nums.size() && nums[start] == key) {
    return start;
  }
  // binary search between [max, nums.length) - descending
  start = maxIndex;
  end = nums.size();
  while (start < end) {
    int middle = start + (end - start) / 2;
    if (nums[middle] <= key) {
      end = middle;
    } else {
      start = middle + 1;
    }
  }
  return (start < nums.size() && nums[start] == key) ? start : -1;
}

// Test
int main() {
  vector<int> nums1 = {1, 3, 8, 4, 3};
  cout << searchBitonicArray(nums1, 4) << endl; // 3
  
  vector<int> nums2 = {3, 8, 3, 1};
  cout << searchBitonicArray(nums2, 8) << endl; // 1
  
  vector<int> nums3 = {1, 3, 8, 12};
  cout << searchBitonicArray(nums3, 12) << endl; // 3
  
  vector<int> nums4 = {10, 9, 8};
  cout << searchBitonicArray(nums4, 10) << endl; // 0
  
  vector<int> nums5 = {10, 9, 8};
  cout << searchBitonicArray(nums5, 12) << endl; // -1
  
  return 0;
}

