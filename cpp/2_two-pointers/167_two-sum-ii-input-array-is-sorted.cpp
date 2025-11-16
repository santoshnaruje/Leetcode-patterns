/**
 *
 * Problem:
 * Given an array of sorted numbers and a target sum, find a pair in the array whose sum
 * is equal to the given target. Write a function to return the indices (1-based index)
 * of the two numbers (i.e. the pair) such that they add up to the given target.
 * https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/
 *
 * Example 1:
 * Input: [1, 2, 3, 4, 6], target=6
 * Output: [2, 4]
 * Explanation: The numbers at index 2 and 4 add up to 6: 2+4=6
 *
 * Example 2:
 * Input: [2, 5, 9, 11], target=11
 * Output: [1, 3]
 * Explanation: The numbers at index 1 and 3 add up to 11: 2+9=11
 *
 * Time: O(n)
 * Space: O(1)
 *
 * @param vector<int> sortedArray
 * @param int targetSum
 * @return vector<int>
 */
#include <vector>
#include <iostream>

using namespace std;

vector<int> twoSumIIInputArrayIsSorted(vector<int>& sortedArray, int targetSum) {
  int left = 0;
  int right = sortedArray.size() - 1;

  while (left < right) {
    int sum = sortedArray[left] + sortedArray[right];
    if (sum == targetSum) {
      return {left + 1, right + 1}; // index is 1-based as requested
    }
    if (sum < targetSum) {
      left++;
    } else {
      right--;
    }
  }
  return {};
}

// Test
int main() {
  vector<int> arr1 = {1, 2, 3, 4, 6};
  vector<int> result1 = twoSumIIInputArrayIsSorted(arr1, 6);
  for (int idx : result1) {
    cout << idx << " ";
  }
  cout << endl; // 2 4
  
  vector<int> arr2 = {2, 5, 9, 11};
  vector<int> result2 = twoSumIIInputArrayIsSorted(arr2, 11);
  for (int idx : result2) {
    cout << idx << " ";
  }
  cout << endl; // 1 3
  
  return 0;
}

