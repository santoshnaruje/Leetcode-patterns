/**
 *
 * Problem:
 * Find the maximum index in a given Bitonic array. An array is considered bitonic if it
 * is monotonically increasing and then monotonically decreasing. Monotonically
 * increasing or decreasing means that for any index i in the array `arr[i] != arr[i+1]`.
 * https://leetcode.com/problems/find-peak-element/
 *
 * Example 1:
 * Input: [1, 3, 8, 12, 4, 2]
 * Output: 3
 * Explanation: The maximum number in the input bitonic array is '12'.
 *
 * Example 2:
 * Input: [3, 8, 3, 1]
 * Output: 1
 *
 *
 * Time: O(log n)
 * Space: O(1)
 *
 * @param vector<int> nums
 * @return int
 */
#include <vector>
#include <iostream>

using namespace std;

int findBitonicArrayMaximum(vector<int>& nums) {
  int start = 0;
  int end = nums.size();
  while (start < end) {
    int middle = start + (end - start) / 2;
    /**
     * We are trying to find the 1st element who is larger than its next, that is,
     * the smallest index whose value is larger than its next. For binary search,
     * if the `middle` is larger than its next, then we need to continue search in the
     * left part (i.e. to change `end`), that's why we use
     * `nums[middle] > nums[middle + 1]` below. Also remember that the binary search
     * will return `start` as the smallest index which can make the "end change
     * condition" true, that's exactly what we are looking for.
     *
     * Note: we need to cater a special condition here: if `middle` is the last index
     * we should also change `end` because there's no next element, or we can consider
     * the next element is -Infinity.
     */
    if (middle == nums.size() - 1 || nums[middle] > nums[middle + 1]) {
      end = middle;
    } else {
      start = middle + 1;
    }
  }
  /**
   * `start` won't be `nums.size()` because when `middle` is the last element above,
   * we change `end` directly, that will guarantee `middle + 1 (nums.size())` won't
   * be a valid candidate for the final `start`, that's why we don't need to check
   * `start == nums.size() ? start - 1 : start` here.
   */
  return start;
}

// Test
int main() {
  vector<int> nums1 = {1, 3, 8, 12, 4, 2};
  cout << findBitonicArrayMaximum(nums1) << endl; // 3
  
  vector<int> nums2 = {3, 8, 3, 1};
  cout << findBitonicArrayMaximum(nums2) << endl; // 1
  
  vector<int> nums3 = {1, 3, 8, 12};
  cout << findBitonicArrayMaximum(nums3) << endl; // 3
  
  vector<int> nums4 = {10, 9, 8};
  cout << findBitonicArrayMaximum(nums4) << endl; // 0
  
  return 0;
}

