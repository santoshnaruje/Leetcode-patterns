/**
 *
 * Problem:
 * Given an array of unsorted numbers and a target number, find all unique quadruplets in
 * it, whose sum is equal to the target number. Notice that the solution set must not
 * contain duplicate quadruplets.
 * https://leetcode.com/problems/4sum/
 *
 * Example 1:
 * Input: [4, 1, 2, -1, 1, -3], target=1
 * Output: [[-3, -1, 1, 4], [-3, 1, 1, 2]]
 * Explanation: Both the quadruplets add up to the target.
 *
 * Example 2:
 * Input: [2, 0, -1, 1, -2, 2], target=2
 * Output: [[-2, 0, 2, 2], [-1, 0, 1, 2]]
 * Explanation: Both the quadruplets add up to the target.
 *
 * Time: O(n^3) <- O(nlog(n)) + O(n^3)
 * Space: O(n) <- merge sort
 *
 * Note: similar as 15_3sum.js, check the detailed explanation there.
 *
 * @param vector<int> array
 * @param int targetSum
 * @return vector<vector<int>>
 */
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

vector<vector<int>> quadrupleSumToTarget(vector<int>& array, int targetSum) {
  // O(nlog(n))
  sort(array.begin(), array.end());

  vector<vector<int>> result;

  // O(n)
  for (int i = 0; i <= (int)array.size() - 4; i++) {
    if (i > 0 && array[i] == array[i - 1]) {
      continue;
    }

    // O(n)
    for (int j = i + 1; j <= (int)array.size() - 3; j++) {
      /**
       * Can't use `j > 0` here, because j is always larger than 0, what we want to
       * skip is when j is at least at its 2nd position (1st position is i + 1)
       */
      if (j > i + 1 && array[j] == array[j - 1]) {
        continue;
      }

      int left = j + 1;
      int right = array.size() - 1;

      // O(n)
      while (left < right) {
        int num1 = array[left];
        int num2 = array[right];
        int sum = array[i] + array[j] + num1 + num2;
        if (sum == targetSum) {
          result.push_back({array[i], array[j], array[left], array[right]});
          left++;
          right--;
          while (left < right && array[left] == num1) {
            left++;
          }
          while (left < right && array[right] == num2) {
            right--;
          }
        } else if (sum < targetSum) {
          while (left < right && array[left] == num1) {
            left++;
          }
        } else {
          while (left < right && array[right] == num2) {
            right--;
          }
        }
      }
    }
  }

  return result;
}

// Test
int main() {
  vector<int> arr1 = {4, 1, 2, -1, 1, -3};
  vector<vector<int>> result1 = quadrupleSumToTarget(arr1, 1);
  for (auto& quad : result1) {
    cout << "[";
    for (int i = 0; i < quad.size(); i++) {
      cout << quad[i];
      if (i < quad.size() - 1) cout << ", ";
    }
    cout << "]" << endl;
  }
  
  vector<int> arr2 = {2, 0, -1, 1, -2, 2};
  vector<vector<int>> result2 = quadrupleSumToTarget(arr2, 2);
  for (auto& quad : result2) {
    cout << "[";
    for (int i = 0; i < quad.size(); i++) {
      cout << quad[i];
      if (i < quad.size() - 1) cout << ", ";
    }
    cout << "]" << endl;
  }
  
  return 0;
}

