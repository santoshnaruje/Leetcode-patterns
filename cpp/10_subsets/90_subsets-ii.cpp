/**
 *
 * Problem:
 * Given a set of numbers that might contain duplicates, find all of its distinct
 * subsets.
 * https://leetcode.com/problems/subsets-ii/
 *
 * Example 1:
 * Input: [1, 3, 3]
 * Output: [], [1], [3], [1,3], [3,3], [1,3,3]
 *
 * Example 2:
 * Input: [1, 5, 3, 3]
 * Output: [], [1], [5], [3], [1,5], [1,3], [5,3], [1,5,3], [3,3], [1,3,3], [3,3,5],
 * [1,5,3,3]
 *
 *
 * Time:O(n 2^n)
 * Space: O(n 2^n) <- result
 *
 * @param vector<int> nums
 * @return vector<vector<int>>
 */
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

void backtrack(vector<int>& nums, vector<int>& curResult, int startIndex, vector<vector<int>>& result) {
  // O(n) to copy an array
  result.push_back(curResult);
  for (int i = startIndex; i < nums.size(); i++) {
    /**
     * This is similar as 78_subsets problem, the only difference here is we need
     * to skip the consecutive duplicates. For example, [1, 3, 3], we first process
     * 1 and get [1], and then process the first 3 and get [1, 3], and then second 3
     * [1, 3, 3] (refer to the tree in 78_subsets), then back to [1, 3], then
     * back to [1], at this moment (`startIndex = 0` and `i = 2`), if we process i = 2
     * we will get duplicate record [1, 3], so the logic here is to skip this one.
     *
     * So basically we need to check `i` and `i - 1` when `i > startIndex`, but
     * when `i === startIndex`, we still need to process the duplicates, think about
     * [3, 3].
     *
     * Note: in order to make it work, we need to sort the array to make sure the
     * duplicates always appear together.
     */
    if (i > startIndex && nums[i] == nums[i - 1]) {
      continue;
    }
    curResult.push_back(nums[i]);
    backtrack(nums, curResult, i + 1, result);
    curResult.pop_back();
  }
}

vector<vector<int>> findSubsetsWithDuplicates(vector<int>& nums) {
  // O(n * log(n))
  sort(nums.begin(), nums.end());
  vector<vector<int>> subsets;
  vector<int> curResult;
  backtrack(nums, curResult, 0, subsets);
  return subsets;
}

// Test
int main() {
  vector<int> nums1 = {1, 3, 3};
  vector<vector<int>> result1 = findSubsetsWithDuplicates(nums1);
  for (auto& subset : result1) {
    cout << "[";
    for (int i = 0; i < subset.size(); i++) {
      cout << subset[i];
      if (i < subset.size() - 1) cout << ",";
    }
    cout << "] ";
  }
  cout << endl; // [[], [1], [1,3], [1,3,3], [3], [3,3]]
  
  vector<int> nums2 = {1, 5, 3, 3};
  vector<vector<int>> result2 = findSubsetsWithDuplicates(nums2);
  for (auto& subset : result2) {
    cout << "[";
    for (int i = 0; i < subset.size(); i++) {
      cout << subset[i];
      if (i < subset.size() - 1) cout << ",";
    }
    cout << "] ";
  }
  cout << endl;
  
  return 0;
}

