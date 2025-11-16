/**
 *
 * Problem:
 * Given an array containing 0s and 1s, if you are allowed to replace no more than 'k' 0s
 * with 1s, find the length of the longest contiguous subarray having all 1s.
 * https://leetcode.com/problems/max-consecutive-ones-iii/
 *
 * Example 1:
 * Input: Array=[0, 1, 1, 0, 0, 0, 1, 1, 0, 1, 1], k=2
 * Output: 6
 * Explanation: Replace the '0' at index 5 and 8 to have the longest contiguous subarray of
 * 1s having length 6.
 *
 * Example 2:
 * Input: Array=[0, 1, 0, 0, 1, 1, 0, 1, 1, 0, 0, 1, 1], k=3
 * Output: 9
 * Explanation: Replace the '0' at index 6, 9, and 10 to have the longest contiguous subarray
 * of 1s having length 9.
 *
 * Time: O(n)
 * Space: O(1)
 *
 * Note: exactly the same as 424_longest-repeating-character-replacement.js, see detail
 * explanations there, the only difference is for this problem we only care the count of
 * the "1" (no charCountMap required).
 *
 * @param vector<int> array
 * @param int k
 * @return int
 */
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

int maxConsecutiveOnesIII(vector<int>& array, int k) {
  int windowStart = 0;
  int windowEnd = 0;

  int oneCountInWindow = 0;
  int historicalMaxOneCount = 0;

  while (windowEnd < array.size()) {
    if (array[windowEnd] == 1) {
      oneCountInWindow++;
    }
    historicalMaxOneCount = max(historicalMaxOneCount, oneCountInWindow);
    windowEnd++;

    if (historicalMaxOneCount + k < windowEnd - windowStart) {
      if (array[windowStart] == 1) {
        oneCountInWindow--;
      }
      windowStart++;
    }
  }

  return array.size() - windowStart;
}

// Test
int main() {
  vector<int> arr1 = {0, 1, 1, 0, 0, 0, 1, 1, 0, 1, 1};
  cout << maxConsecutiveOnesIII(arr1, 2) << endl; // 6
  
  vector<int> arr2 = {0, 1, 0, 0, 1, 1, 0, 1, 1, 0, 0, 1, 1};
  cout << maxConsecutiveOnesIII(arr2, 3) << endl; // 9
  
  return 0;
}

