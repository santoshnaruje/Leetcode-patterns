/**
 *
 * Problem:
 * Given a set of positive numbers, find the total number of subsets whose sum is equal to
 * a given number. Note: duplication is also counted (check Example 1).
 *
 * Example 1:
 * Input: [1, 1, 2, 3], S=4
 * Output: 3
 * Explanation: The given set has '3' subsets whose sum is '4': [1, 1, 2], [1, 3], [1, 3]
 * Note that we have two similar sets [1, 3], because we have two '1' in our input.
 *
 * Example 2:
 * Input: [1, 2, 7, 1, 5], S=9
 * Output: 3
 * Explanation: The given set has '3' subsets whose sum is '9': [2, 7], [1, 7, 1],
 * [1, 2, 1, 5]
 *
 *
 * Note: this problem is very similar as 10_subsets/40_combination-sum-ii, but that problem
 * we need to get all the actual combinations, not the count, so even the sub-problems
 * are the same (the changing states are the same), but the actual combinations can
 * be different, so that's why for that problem dynamic programming is not appropriate.
 */
#include <vector>
#include <iostream>

using namespace std;

/**
 *
 * Solution 4: bottom-up dynamic programming with reduced space.
 *
 * Time: O(mn) m: `targetSum`
 * Space: O(m) <- for `dp`
 *
 * @param vector<int> nums
 * @param int targetSum
 * @return int
 */
int countOfSubsetSum4(vector<int>& nums, int targetSum) {
  int n = nums.size();
  vector<int> dp(targetSum + 1, 0);
  
  dp[0] = 1;
  for (int i = 1; i <= n; i++) {
    for (int j = targetSum; j >= nums[i - 1]; j--) {
      dp[j] += dp[j - nums[i - 1]];
    }
  }
  
  return dp[targetSum];
}

// Test
int main() {
  vector<int> nums1 = {1, 1, 2, 3};
  cout << countOfSubsetSum4(nums1, 4) << endl; // 3
  
  vector<int> nums2 = {1, 2, 7, 1, 5};
  cout << countOfSubsetSum4(nums2, 9) << endl; // 3
  
  return 0;
}

