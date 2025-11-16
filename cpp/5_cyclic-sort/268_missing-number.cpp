/**
 *
 * Problem:
 * We are given an array containing n distinct numbers taken from the range 0 to
 * n. Since the array has only n numbers out of the total n+1 numbers, find the
 * missing number.
 * https://leetcode.com/problems/missing-number/
 *
 * Example 1:
 * Input: [4, 0, 3, 1]
 * Output: 2
 *
 * Example 2:
 * Input: [8, 3, 5, 2, 4, 6, 0, 1]
 * Output: 7
 *
 * Time: O(n)
 * Space: O(1)
 *
 * @param vector<int> nums
 * @return int
 */
#include <vector>
#include <iostream>

using namespace std;

void swap(vector<int>& array, int i, int j) {
  int temp = array[i];
  array[i] = array[j];
  array[j] = temp;
}

int findMissingNumber(vector<int>& nums) {
  int n = nums.size();
  for (int i = 0; i < n; i++) {
    /**
     * Similar as the problem 0_cyclic-sort, the only difference here:
     *  * the number starts from 0, so index i's correct number is number[i]
     *  * we can't handle number n because the array length is n (holds 0~n),
     * so after swapping, either number n is at it's wrong position (the array
     * contains n), or all numbers are at its correct position (the array does
     * not contain n)
     */
    while (nums[i] != i && nums[i] < n) {
      swap(nums, i, nums[i]);
    }
  }
  for (int i = 0; i < n; i++) {
    if (nums[i] == n) {
      return i;
    }
  }
  return n;
}

// Test
int main() {
  vector<int> arr1 = {4, 0, 3, 1};
  cout << findMissingNumber(arr1) << endl; // 2
  
  vector<int> arr2 = {8, 3, 5, 2, 4, 6, 0, 1};
  cout << findMissingNumber(arr2) << endl; // 7
  
  vector<int> arr3 = {3, 1, 2, 0};
  cout << findMissingNumber(arr3) << endl; // 4
  
  return 0;
}

