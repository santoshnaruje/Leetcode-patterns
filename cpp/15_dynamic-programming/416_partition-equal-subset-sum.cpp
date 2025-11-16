/**
 *
 * Problem:
 * Given a set of positive integer numbers, find if we can partition it into two subsets
 * such that the sum of elements in both subsets is equal.
 * https://leetcode.com/problems/partition-equal-subset-sum/
 *
 * Example 1:
 * Input: [1, 2, 3, 4]
 * Output: true
 * Explanation: The given set can be partitioned into two subsets with equal sum: [1, 4] &
 * [2, 3]
 *
 * Example 2:
 * Input: [1, 1, 3, 4, 7]
 * Output: true
 * Explanation: The given set can be partitioned into two subsets with equal sum:
 * [1, 3, 4] & [1, 7]
 *
 *
 * Note: the problem can be transformed to: given a number array, check if we can find a
 * subset whose sum will be half of the total sum of the array. Obviously, if the total
 * sum is not even number, we can return false directly, cause the array only contains
 * integer.
 */
#include <vector>
#include <iostream>

using namespace std;

/**
 *
 * Solution 4: bottom-up dynamic programming with reduced space.
 *
 * Time: O(mn) m: target sum <- loop to populate `dp`
 * Space: O(m) <- for the `dp`
 *
 * @param vector<int> nums
 * @return bool
 */
bool canPartitionToEqualSum4(vector<int>& nums) {
  int n = nums.size();
  int totalSum = 0;
  for (int i = 0; i < n; i++) {
    totalSum += nums[i];
  }
  // return false directly if the total sum is not even
  if (totalSum % 2) {
    return false;
  }
  int targetSum = totalSum / 2;
  vector<bool> dp(targetSum + 1, false);
  
  dp[0] = true;
  for (int i = 1; i <= n; i++) {
    for (int j = targetSum; j >= nums[i - 1]; j--) {
      dp[j] = dp[j] || dp[j - nums[i - 1]];
    }
    // early return: if we find a `targetSum` column equal to true, return directly
    if (dp[targetSum]) {
      return true;
    }
  }
  return dp[targetSum];
}

// Test
int main() {
  vector<int> nums1 = {1, 2, 3, 4};
  cout << (canPartitionToEqualSum4(nums1) ? "true" : "false") << endl; // true
  
  vector<int> nums2 = {1, 1, 3, 4, 7};
  cout << (canPartitionToEqualSum4(nums2) ? "true" : "false") << endl; // true
  
  vector<int> nums3 = {2, 3, 4, 6};
  cout << (canPartitionToEqualSum4(nums3) ? "true" : "false") << endl; // false
  
  return 0;
}

