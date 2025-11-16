/**
 *
 * Problem:
 * We are given an unsorted array containing n numbers taken from the range 1 to n.
 * The array originally contained all the numbers from 1 to n, but due to a data
 * error, one of the numbers got duplicated which also resulted in one number going
 * missing. Find both these numbers.
 *
 * Example 1:
 * Input: [3, 1, 2, 5, 2]
 * Output: [2, 4]
 * Explanation: '2' is duplicated and '4' is missing.
 *
 * Example 2:
 * Input: [3, 1, 2, 3, 6, 4]
 * Output: [3, 5]
 * Explanation: '3' is duplicated and '5' is missing.
 *
 * Time: O(n)
 * Space: O(1)
 *
 *
 * @param vector<int> nums
 * @return vector<int>
 */
#include <vector>
#include <iostream>

using namespace std;

void swap(vector<int>& array, int i, int j) {
  int temp = array[i];
  array[i] = array[j];
  array[j] = temp;
}

vector<int> findCorruptPair(vector<int>& nums) {
  /**
   * Similar as 287_find-the-duplicate-number, the difference is after finding
   * the number, we can't stop the loop, we need to make sure all the other numbers
   * are being swapped to their correct positions in order to find the missing
   * number below.
   *
   */
  for (int i = 0; i < nums.size(); i++) {
    while (nums[i] != i + 1) {
      if (nums[i] != nums[nums[i] - 1]) {
        swap(nums, i, nums[i] - 1);
      } else {
        break;
      }
    }
  }
  /**
   * Find the missing number: after finding the duplicate number, we just need to
   * go through the array and find the number which is not on its correct position,
   * the number itself is the duplicate number, and the position itself can derive
   * the missing number;
   */
  for (int i = 0; i < nums.size(); i++) {
    if (nums[i] != i + 1) {
      return {nums[i], i + 1};
    }
  }
  return {};
}

// Test
int main() {
  vector<int> arr1 = {3, 1, 2, 5, 2};
  vector<int> result1 = findCorruptPair(arr1);
  for (int val : result1) {
    cout << val << " ";
  }
  cout << endl; // [2, 4]
  
  vector<int> arr2 = {3, 1, 2, 3, 6, 4};
  vector<int> result2 = findCorruptPair(arr2);
  for (int val : result2) {
    cout << val << " ";
  }
  cout << endl; // [3, 5]
  
  return 0;
}

