/**
 *
 * Problem:
 * We are given an unsorted array containing numbers taken from the range 1 to n.
 * The array can have duplicates, which means some numbers will be missing. Find all
 * those missing numbers.
 * https://leetcode.com/problems/find-all-numbers-disappeared-in-an-array/
 *
 * Example 1:
 * Input: [2, 3, 1, 8, 2, 3, 5, 1]
 * Output: 4, 6, 7
 * Explanation: The array should have all numbers from 1 to 8, due to duplicates 4,
 * 6, and 7 are missing.
 *
 * Example 2:
 * Input: [2, 4, 1, 2]
 * Output: 3
 *
 * Time: O(n)
 * Space: O(1)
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

vector<int> findAllMissingNumbers(vector<int>& nums) {
  for (int i = 0; i < nums.size(); i++) {
    /**
     * Still similar as 0_cyclic-sort, but because we might have duplicates,
     * so when swapping, the 2 positions might have the same number, if that
     * happens, this index's corresponding number is missing, we should skip
     * that index.
     */
    while (nums[i] != i + 1 && nums[i] != nums[nums[i] - 1]) {
      swap(nums, i, nums[i] - 1);
    }
  }
  vector<int> result;
  for (int i = 0; i < nums.size(); i++) {
    if (nums[i] != i + 1) {
      result.push_back(i + 1);
    }
  }
  return result;
}

// Test
int main() {
  vector<int> arr1 = {2, 3, 1, 8, 2, 3, 5, 1};
  vector<int> result1 = findAllMissingNumbers(arr1);
  for (int val : result1) {
    cout << val << " ";
  }
  cout << endl; // [4, 6, 7]
  
  vector<int> arr2 = {2, 4, 1, 2};
  vector<int> result2 = findAllMissingNumbers(arr2);
  for (int val : result2) {
    cout << val << " ";
  }
  cout << endl; // [3]
  
  return 0;
}

