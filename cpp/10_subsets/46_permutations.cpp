/**
 *
 * Problem:
 * Given a set of distinct numbers, find all of its permutations. Permutation is
 * defined as the re-arranging of the elements of the set. For example, {1, 2, 3} has
 * the following six permutations:
 *  {1, 2, 3}
 *  {1, 3, 2}
 *  {2, 1, 3}
 *  {2, 3, 1}
 *  {3, 1, 2}
 *  {3, 2, 1}
 * If a set has 'n' distinct elements it will have n! permutations.
 *
 * Example 1:
 * Input: [1,3,5]
 * Output: [1,3,5], [1,5,3], [3,1,5], [3,5,1], [5,1,3], [5,3,1]
 *
 *
 * Time: O(n n!)
 * Space: O(n n!) <- result
 *
 * @param vector<int> nums
 * @return vector<vector<int>>
 */
#include <vector>
#include <iostream>

using namespace std;

void backtrack(vector<int>& nums, vector<int>& curList, vector<bool>& used, vector<vector<int>>& result) {
  if (curList.size() == nums.size()) {
    // O(n) to copy an array
    result.push_back(curList);
  } else {
    /**
     * Similar as 78_subsets, the difference is when we reach the leaf node
     * (say [1, 2, 3]) and then go up to [1] -> [1, 3] (check explanation of
     * 78_subsets), we need to go backward to visit 2 again to get [1, 3, 2].
     * That's why we make use of a `used` array to maintain which number is
     * used in the recursion.
     */
    for (int i = 0; i < nums.size(); i++) {
      if (used[i]) {
        continue;
      }
      curList.push_back(nums[i]);
      used[i] = true;
      backtrack(nums, curList, used, result);
      curList.pop_back();
      used[i] = false;
    }
  }
}

vector<vector<int>> findPermutations(vector<int>& nums) {
  vector<vector<int>> permutations;
  vector<int> curList;
  vector<bool> used(nums.size(), false);
  backtrack(nums, curList, used, permutations);
  return permutations;
}

// Test
int main() {
  vector<int> nums1 = {1, 2, 3};
  vector<vector<int>> result1 = findPermutations(nums1);
  for (auto& perm : result1) {
    cout << "[";
    for (int i = 0; i < perm.size(); i++) {
      cout << perm[i];
      if (i < perm.size() - 1) cout << ",";
    }
    cout << "] ";
  }
  cout << endl;
  // [[1, 2, 3], [1, 3, 2], [2, 1, 3], [2, 3, 1], [3, 1, 2], [3, 2, 1]
  
  vector<int> nums2 = {1, 3, 5};
  vector<vector<int>> result2 = findPermutations(nums2);
  for (auto& perm : result2) {
    cout << "[";
    for (int i = 0; i < perm.size(); i++) {
      cout << perm[i];
      if (i < perm.size() - 1) cout << ",";
    }
    cout << "] ";
  }
  cout << endl;
  // [[1, 3, 5], [1, 5, 3], [3, 1, 5], [3, 5, 1], [5, 1, 3], [5, 3, 1]]
  
  return 0;
}

