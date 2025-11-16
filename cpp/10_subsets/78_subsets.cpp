/**
 *
 * Problem:
 * Given a set with distinct elements, find all of its distinct subsets.
 * https://leetcode.com/problems/subsets/
 *
 * Example 1:
 * Input: [1, 3]
 * Output: [], [1], [3], [1,3]
 *
 * Example 2:
 * Input: [1, 5, 3]
 * Output: [], [1], [5], [3], [1,5], [1,3], [5,3], [1,5,3]
 *
 *
 * Time: O(n 2^n)
 * Space: O(n 2^n) <- result
 *
 * @param vector<int> nums
 * @return vector<vector<int>>
 */
#include <vector>
#include <iostream>

using namespace std;

vector<vector<int>> findSubsets(vector<int>& nums) {
  vector<vector<int>> subsets;
  subsets.push_back({});
  /**
   * This is like a BFS, starting form an empty [] in the final subsets, for each
   * number, we concat the number with all the items in the subsets. If we think
   * the whole process as a tree, the constructing of the final subsets is like
   * BFS of the tree.
   *
   *                                     []
   *                           /                 \
   *  processing 1            []                 [1]
   *                     /         \         /         \
   *  processing 5      []         [5]      [1]       [1,5]
   *                   / \        /   \     / \        /   \
   *  processing 3   []   [3]   [5]  [5,3] [1] [1,5] [1,5] [1,5,3]
   *
   * We can also notice the total time complexity is O(2^n), cause the processing of
   * each number will increase the result sets double.
   *
   */
  for (int i = 0; i < nums.size(); i++) {
    int curLength = subsets.size();
    for (int j = 0; j < curLength; j++) {
      // O(n) for push_back because a new array is constructed
      vector<int> newSubset = subsets[j];
      newSubset.push_back(nums[i]);
      subsets.push_back(newSubset);
    }
  }
  return subsets;
}

/**
 * A more general solution with backtracking, if we think the whole process as
 * a tree, the constructing of the subsets is like DFS of the tree.
 */
void backtrack(vector<int>& nums, vector<int>& curList, int startIndex, vector<vector<int>>& result) {
  // O(n) to copy an array
  result.push_back(curList);
  for (int i = startIndex; i < nums.size(); i++) {
    // make decision
    curList.push_back(nums[i]);
    backtrack(nums, curList, i + 1, result);
    /**
     * The tricky part of understanding this is to think through when is the first
     * pop_back() happened, take [1, 5, 3] as an example, when `i + 1 === nums.size()`,
     * (i = 2), `backtrack()` will return immediately (after pushing to `result`),
     * then pop_back() runs. At this moment, `startIndex = 2` and `i = 2`, after pop_back()
     * `curList = [1, 5]`, the backtrack() call for `startIndex = 2` will end
     * (because the for loop ends), the recursion goes back to its parent call
     * (startIndex = 1, i = 1), then 2nd pop_back() runs, after that `curList = [1]`
     * and `startIndex = 1` and `i = 2`, then `curList` will be [1, 3]. So the first
     * 2 pop_back() happen together, the tree traverse from level 3 to level 1.
     */
    // revoke decision
    curList.pop_back();
  }
}

vector<vector<int>> findSubsetsBacktrack(vector<int>& nums) {
  vector<vector<int>> subsets;
  vector<int> curList;
  backtrack(nums, curList, 0, subsets);
  return subsets;
}

// Test
int main() {
  vector<int> nums1 = {1, 3};
  vector<vector<int>> result1 = findSubsets(nums1);
  for (auto& subset : result1) {
    cout << "[";
    for (int i = 0; i < subset.size(); i++) {
      cout << subset[i];
      if (i < subset.size() - 1) cout << ",";
    }
    cout << "] ";
  }
  cout << endl; // [[], [1], [3] [1, 3]]
  
  vector<int> nums2 = {1, 5, 3};
  vector<vector<int>> result2 = findSubsets(nums2);
  for (auto& subset : result2) {
    cout << "[";
    for (int i = 0; i < subset.size(); i++) {
      cout << subset[i];
      if (i < subset.size() - 1) cout << ",";
    }
    cout << "] ";
  }
  cout << endl; // [[], [1], [5], [1,5], [3], [1,3], [5,3], [1,5,3]]
  
  return 0;
}

