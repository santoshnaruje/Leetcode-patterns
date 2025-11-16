/**
 *
 * Problem:
 * You are given a set of non-negative numbers and a target sum 'S'. Each number should be
 * assigned either a '+' or '-' sign. We need to find the total ways to assign symbols to
 * make the sum of the numbers equal to the target 'S'.
 * https://leetcode.com/problems/target-sum/
 *
 *
 * Example 1:
 * Input: [1, 1, 2, 3], S=1
 * Output: 3
 * Explanation: The given set has '3' ways to make a sum of '1':
 * +1-1-2+3 & -1+1-2+3 & +1+1+2-3
 *
 * Example 2:
 * Input: [1, 2, 7, 1], S=9
 * Output: 2
 * Explanation: The given set has '2' ways to make a sum of '9': [+1+2+7-1] & [-1+2+7+1]
 */
#include <vector>
#include <iostream>

using namespace std;

/**
 *
 * Solution 5: Smaller sum range.
 * Based on the above analysis, the sum range for DP will be [-totalSum, totalSum],
 * we can shrink this range by utilizing another fact: consider the array can be
 * divided into 2 subsets, one with positive symbol (marked a P) and the other with
 * negative symbol (marked as N), so we have
 *  * `sum(P) + sum(N) = totalSum`
 *  * `sum(P) - sum(N) = targetSum`
 * If we combine these 2 formula together, we have
 *  * `(sum(P) + sum(N)) + (sum(P) - sum(N)) = totalSum + targetSum` =>
 * `2 * sum(P) = totalSum + targetSum`
 * So the problem become the same as 416_partition-equal-subset-sum, e.g. find a
 * subset P whose sum equal to `(totalSum + targetSum)/2`, but instead of returning
 * true/false, this problem we need to return the ways.
 *
 * Time: O(mn) m: (totalSum + targetSum) / 2
 * Space: O(m)
 *
 * @param vector<int> nums
 * @param int targetSum
 * @return int
 */
int findTargetSumWays5(vector<int>& nums, int targetSum) {
  int totalSum = 0;
  int n = nums.size();
  for (int i = 0; i < n; i++) {
    totalSum += nums[i];
  }
  
  if (targetSum > totalSum || (totalSum + targetSum) % 2) {
    return 0;
  }
  
  int sum = (totalSum + targetSum) / 2;
  vector<int> dp(sum + 1, 0);
  dp[0] = 1;
  
  for (int i = 1; i <= nums.size(); i++) {
    for (int j = sum; j >= nums[i - 1]; j--) {
      dp[j] = dp[j] + dp[j - nums[i - 1]];
    }
  }
  return dp[sum];
}

// Test
int main() {
  vector<int> nums1 = {1, 1, 2, 3};
  cout << findTargetSumWays5(nums1, 1) << endl; // 3
  
  vector<int> nums2 = {1, 2, 7, 1};
  cout << findTargetSumWays5(nums2, 9) << endl; // 2
  
  return 0;
}

