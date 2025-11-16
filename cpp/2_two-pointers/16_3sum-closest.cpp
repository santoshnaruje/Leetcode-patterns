/**
 *
 * Problem:
 * Given an array of unsorted numbers and a target number, find a triplet in the array
 * whose sum is as close to the target number as possible, return the sum of the triplet.
 * If there are more than one such triplet, return the sum of the triplet with the
 * smallest sum.
 * https://leetcode.com/problems/3sum-closest/
 *
 * Example 1:
 * Input: [-2, 0, 1, 2], target=2
 * Output: 1
 * Explanation: The triplet [-2, 1, 2] has the closest sum to the target.
 *
 * Example 2:
 * Input: [-3, -1, 1, 2], target=1
 * Output: 0
 * Explanation: The triplet [-3, 1, 2] has the closest sum to the target.
 *
 * Time: O(n^2) <- O(nlog(n)) + O(n^2)
 * Space: O(n) <- merge sort
 *
 * Note: similar approach as 15_3sum.js, check there for detailed explanation.
 *
 * @param vector<int> array
 * @param int targetSum
 * @return int
 */
#include <vector>
#include <algorithm>
#include <climits>
#include <cmath>
#include <iostream>

using namespace std;

int tripletSumCloseToTarget(vector<int>& array, int targetSum) {
  // O(nlog(n))
  sort(array.begin(), array.end());

  int minSum = INT_MAX;

  // O(n)
  for (int i = 0; i <= (int)array.size() - 3; i++) {
    int left = i + 1;
    int right = array.size() - 1;

    // O(n)
    while (left < right) {
      int sum = array[i] + array[left] + array[right];
      if (sum == targetSum) {
        return targetSum;
      }
      if (sum < targetSum) {
        left++;
      } else {
        right--;
      }
      if (
        // 1st condition: find the smallest diff
        abs(targetSum - sum) < abs(targetSum - minSum) ||
        // 2nd condition: find the smaller one if the diff are the same
        (abs(targetSum - sum) == abs(targetSum - minSum) &&
          sum < targetSum)
      ) {
        minSum = sum;
      }
    }
  }

  return minSum;
}

// Test
int main() {
  vector<int> arr1 = {-2, 0, 1, 2};
  cout << tripletSumCloseToTarget(arr1, 2) << endl; // 1
  
  vector<int> arr2 = {-3, -1, 1, 2};
  cout << tripletSumCloseToTarget(arr2, 1) << endl; // 0
  
  return 0;
}

