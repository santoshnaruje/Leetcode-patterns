/**
 *
 * Problem:
 * Given an array of unsorted numbers, find all unique triplets in it that add up to zero.
 * Notice that the solution set must not contain duplicate triplets.
 * https://leetcode.com/problems/3sum/
 *
 * Example 1:
 * Input: [-3, 0, 1, 2, -1, 1, -2]
 * Output: [[-3, 1, 2], [-2, 0, 2], [-2, 1, 1], [-1, 0, 1]]
 * Explanation: There are four unique triplets whose sum is equal to zero.
 *
 * Example 2:
 * Input: [-5, 2, -1, -2, 3]
 * Output: [[-5, 2, 3], [-2, -1, 3]]
 * Explanation: There are two unique triplets whose sum is equal to zero.
 *
 * Time: O(n^2) <- O(nlog(n)) + O(n^2)
 * Space: O(n) <- merge sort
 *
 * @param vector<int> array
 * @return vector<vector<int>>
 */
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

vector<vector<int>> tripletSumToZero(vector<int>& array) {
  // edge case check: no triplets if the array length is less than 3
  if (array.size() < 3) {
    return {};
  }

  /**
   * We want to convert this question to the 167_two-sum-ii-input-array-is-sorted, so
   * sort the array first, then we can loop the array, for each loop, pick the current
   * number as the first number, then find the other two numbers in the remaining array
   * (same as 167_two-sum-ii-input-array-is-sorted)
   *
   * Time: O(nlong(n)) fastest sorting
   */
  sort(array.begin(), array.end());

  vector<vector<int>> result;
  // O(n)
  for (int i = 0; i <= (int)array.size() - 3; i++) {
    // If the current number is positive, it's not possible to find the triplets
    if (array[i] > 0) {
      break;
    }

    /**
     * If the current number is the same as previous one, skip it because we don't
     * want duplicate result
     */
    if (i > 0 && array[i] == array[i - 1]) {
      continue;
    }

    /**
     * Same as 167_two-sum-ii-input-array-is-sorted, the only difference is the left
     * pointer always started from `i+1`
     */
    int targetSum = -array[i];
    int left = i + 1;
    int right = array.size() - 1;
    // O(n)
    while (left < right) {
      int num1 = array[left];
      int num2 = array[right];
      int sum = num1 + num2;
      if (sum == targetSum) {
        result.push_back({array[i], array[left], array[right]});
        left++;
        right--;
        /**
         * This is the key logic to prevent duplicate result: once we find a match
         * in the remaining array, we should check the next left/right, if
         * they are the same as the last left/right, we should skip it to prevent
         * duplicate result.
         */
        while (left < right && array[left] == num1) {
          left++;
        }
        while (right > left && array[right] == num2) {
          right--;
        }
      } else if (sum > targetSum) {
        while (right > left && array[right] == num2) {
          right--;
        }
      } else {
        while (left < right && array[left] == num1) {
          left++;
        }
      }
    }
  }
  return result;
}

// Test
int main() {
  vector<int> arr1 = {-3, 0, 1, 2, -1, 1, -2};
  vector<vector<int>> result1 = tripletSumToZero(arr1);
  for (auto& triplet : result1) {
    cout << "[";
    for (int i = 0; i < triplet.size(); i++) {
      cout << triplet[i];
      if (i < triplet.size() - 1) cout << ", ";
    }
    cout << "]" << endl;
  }
  
  vector<int> arr2 = {-5, 2, -1, -2, 3};
  vector<vector<int>> result2 = tripletSumToZero(arr2);
  for (auto& triplet : result2) {
    cout << "[";
    for (int i = 0; i < triplet.size(); i++) {
      cout << triplet[i];
      if (i < triplet.size() - 1) cout << ", ";
    }
    cout << "]" << endl;
  }
  
  return 0;
}

