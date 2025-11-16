/**
 *
 * Problem:
 * Given a set of positive numbers, partition the set into two subsets with minimum
 * difference between their subset sums.
 *
 * Example 1:
 * Input: [1, 2, 3, 9]
 * Output: 3
 * Explanation: We can partition the given set into two subsets where minimum absolute
 * difference between the sum of numbers is '3'. Following are the two subsets:
 * [1, 2, 3] & [9].
 *
 * Example 2:
 * Input: [1, 2, 7, 1, 5]
 * Output: 0
 * Explanation: We can partition the given set into two subsets where minimum absolute
 * difference between the sum of number is '0'. Following are the two subsets:
 * [1, 2, 5] & [7, 1].
 */
#include <vector>
#include <iostream>

using namespace std;

/**
 *
 * Solution 4: bottom-up dynamic programming with reduced space.
 *
 * Time: O(mn) m: total sum
 * Space: O(m)
 *
 * @param vector<int> nums
 * @return int
 */
int minimumSubsetSumDiff4(vector<int>& nums) {
  int n = nums.size();
  int totalSum = 0;
  for (int i = 0; i < n; i++) {
    totalSum += nums[i];
  }
  int maxSum = totalSum / 2;
  vector<bool> dp(maxSum + 1, false);
  dp[0] = true;
  for (int i = 1; i <= n; i++) {
    for (int j = maxSum; j >= nums[i - 1]; j--) {
      dp[j] = dp[j] || dp[j - nums[i - 1]];
    }
  }
  for (int j = dp.size() - 1; j >= 0; j--) {
    if (dp[j]) {
      return totalSum - 2 * j;
    }
  }
  return totalSum;
}

// Test
int main() {
  vector<int> nums1 = {1, 2, 3, 9};
  cout << minimumSubsetSumDiff4(nums1) << endl; // 3
  
  vector<int> nums2 = {1, 2, 7, 1, 5};
  cout << minimumSubsetSumDiff4(nums2) << endl; // 0
  
  vector<int> nums3 = {1, 3, 100, 4};
  cout << minimumSubsetSumDiff4(nums3) << endl; // 92
  
  return 0;
}

